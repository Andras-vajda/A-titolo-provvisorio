{-|
Module      : Frobenius
Description : Risolutore completo e verificato per il Problema di Frobenius
Copyright   : (c) M.A.W. 1968
License     : MIT

Implementazione funzionale pura del risolutore per il Problema di Frobenius
in Haskell, erede della versione originaria dell'Autore in Miranda.
Fornisce:
  * Formula chiusa di Sylvester per n = 2 (frobeniusN2),
  * Punto fisso nel semianello tropicale min-plus (frobeniusRoundRobin),
  * Crivello booleano incapsulato nella monade ST (frobeniusSieve),
  * Calcolo dell'insieme di Apery e degli invarianti del semigruppo numerico
    (aperySet, frobeniusSymbolic, semigroupGenus, isSymmetricSemigroup).
-}

module Frobenius
  ( -- * Funzioni principali
    frobenius
  , frobeniusWithAlgorithm
  , frobeniusN2
  , frobeniusRoundRobin
  , frobeniusSieve
  , frobeniusSymbolic
    -- * Invarianti dei semigruppi numerici
  , aperySet
  , semigroupGenus
  , isSymmetricSemigroup
    -- * Funzioni di supporto
  , gcd'
  , lcm'
  , isRepresentable
    -- * Test e benchmark
  , testKnownCases
  , benchmarkAlgorithms
  , main
    -- * Tipi
  , Algorithm(..)
  ) where

import Control.Exception (evaluate)
import Control.Monad (forM_, unless, when)
import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, freeze, newArray, readArray, writeArray)
import Data.Array.Unboxed (UArray, (!))
import Data.Bits (bit, testBit, (.|.))
import Data.List (foldl', nub, sort)
import qualified Data.Map.Strict as Map
import Data.STRef (STRef, modifySTRef', newSTRef, readSTRef, writeSTRef)
import Data.Word (Word8)
import System.CPUTime (getCPUTime)
import Text.Printf (printf)

-- | Strategia risolutiva selezionabile dall'utente.
data Algorithm
  = Auto        -- ^ Selezione automatica euristica
  | ClosedForm  -- ^ Formula chiusa di Sylvester (solo n = 2)
  | RoundRobin  -- ^ Punto fisso sulle classi di resto modulo a_1
  | Sieve       -- ^ Crivello booleano in monade ST
  | Symbolic    -- ^ Calcolo via insieme di Apery Ap(S, a_1)
  deriving (Show, Eq)

-- | Normalizza l'input: richiede interi positivi, ordina e deduplica.
normalizeCoins :: [Integer] -> [Integer]
normalizeCoins xs = if any (<= 0) xs then error "Moneta non positiva" else nub (sort xs)

-- | Verifica la coprimalita' globale (MCD = 1) di una lista non vuota.
coprimeCoins :: [Integer] -> Bool
coprimeCoins []     = False
coprimeCoins (x:xs) = foldl' gcd' x xs == 1

-- | Algoritmo binario di Stein per il Massimo Comun Divisore.
gcd' :: Integer -> Integer -> Integer
gcd' 0 b = abs b
gcd' a 0 = abs a
gcd' a b = gcdBinary (abs a) (abs b)
  where
    gcdBinary u v
      | u == v          = u
      | u == 0          = v
      | v == 0          = u
      | even u && even v = 2 * gcdBinary (u `div` 2) (v `div` 2)
      | even u          = gcdBinary (u `div` 2) v
      | even v          = gcdBinary u (v `div` 2)
      | u > v           = gcdBinary ((u - v) `div` 2) v
      | otherwise       = gcdBinary ((v - u) `div` 2) u

-- | Minimo comune multiplo con divisione preventiva anti-overflow.
lcm' :: Integer -> Integer -> Integer
lcm' a b
  | a == 0 || b == 0 = 0
  | otherwise        = abs a * (abs b `div` gcd' a b)

-- | Interfaccia principale con selezione automatica dell'algoritmo.
frobenius :: [Integer] -> Integer
frobenius = frobeniusWithAlgorithm Auto

-- | Selezione esplicita o euristica dell'algoritmo risolutivo.
frobeniusWithAlgorithm :: Algorithm -> [Integer] -> Integer
frobeniusWithAlgorithm algo coins =
  let normalizedCoins = normalizeCoins coins
  in case normalizedCoins of
    []     -> error "L'insieme delle monete non puo' essere vuoto"
    (1:_)  -> -1
    [_]    -> error "Una singola moneta maggiore di 1 ha MCD /= 1"
    [a, b] -> frobeniusN2 a b
    cs
      | not (coprimeCoins cs) ->
          error "Le monete devono avere MCD = 1"
      | otherwise -> case algo of
          Auto       -> chooseAlgorithm cs
          ClosedForm -> error "Formula chiusa applicabile solo per n = 2"
          RoundRobin -> frobeniusRoundRobin cs
          Sieve      -> frobeniusSieve cs
          Symbolic   -> frobeniusSymbolic cs
  where
    chooseAlgorithm cs
      | length cs <= 4 && head cs < 1000 = frobeniusRoundRobin cs
      | head cs < 20 && length cs <= 6   = frobeniusSieve cs
      | otherwise                        = frobeniusRoundRobin cs

-- | Formula chiusa di Sylvester per due monete coprime: g(a, b) = a*b - a - b.
frobeniusN2 :: Integer -> Integer -> Integer
frobeniusN2 a b
  | a <= 0 || b <= 0 = error "Le monete devono essere positive"
  | a > b            = frobeniusN2 b a
  | gcd' a b /= 1    = error "Le monete devono essere coprime (MCD = 1)"
  | a == 1           = -1
  | otherwise        = a * b - a - b

-- | Calcola l'insieme di Apery Ap(S, a_1) come mappa resto -> minimo rappresentabile,
-- mediante convergenza al punto fisso nel semianello tropicale min-plus.
aperySet :: [Integer] -> Map.Map Integer Integer
aperySet coins =
  let sortedCoins = normalizeCoins coins
  in case sortedCoins of
    []    -> error "L'insieme delle monete non puo' essere vuoto"
    (1:_) -> Map.singleton 0 0
    [_]   -> error "Servono almeno due monete distinte (o la moneta 1)"
    (a:rest)
      | not (coprimeCoins (a:rest)) ->
          error "Le monete devono avere MCD = 1"
      | otherwise -> untilStable (Map.singleton 0 0)
      where
        untilStable states
          | states == nextStates = states
          | otherwise            = untilStable nextStates
          where
            nextStates = foldl' (applyCoin a) states rest

        applyCoin modulo states coin =
          Map.foldlWithKey' updateState states states
          where
            updateState acc r v =
              let r' = (r + coin) `mod` modulo
                  v' = v + coin
              in Map.insertWith min r' v' acc

-- | Algoritmo Round-Robin: punto fisso sulle classi di resto e formula
-- di Brauer-Shockley g(S) = max Ap(S, a_1) - a_1.
frobeniusRoundRobin :: [Integer] -> Integer
frobeniusRoundRobin coins =
  let sortedCoins = normalizeCoins coins
  in case sortedCoins of
    []     -> error "L'insieme delle monete non puo' essere vuoto"
    (1:_)  -> -1
    [_]    -> error "Servono almeno due monete distinte"
    [a, b] -> frobeniusN2 a b
    cs@(a:_) ->
      let finalStates = aperySet cs
      in maximum (Map.elems finalStates) - a

-- | Limite superiore sempre valido: min(Schur-Brauer, Erdos-Graham).
guaranteedBound :: [Integer] -> Integer
guaranteedBound sortedCoins =
  let a1     = head sortedCoins
      an     = last sortedCoins
      aPrev  = sortedCoins !! (length sortedCoins - 2)
      n      = toInteger (length sortedCoins)
      schur  = a1 * an - a1 - an
      eg     = 2 * aPrev * (an `div` n) - an
  in min schur eg

-- | Crivello booleano in monade ST con array compatto Word8 (8 bit/byte).
frobeniusSieve :: [Integer] -> Integer
frobeniusSieve coins =
  let sortedCoins = normalizeCoins coins
  in case sortedCoins of
    []     -> error "L'insieme delle monete non puo' essere vuoto"
    (1:_)  -> -1
    [_]    -> error "Servono almeno due monete distinte"
    [a, b] -> frobeniusN2 a b
    cs
      | not (coprimeCoins cs) -> error "Le monete devono avere MCD = 1"
      | otherwise             -> findLargestNonRepresentable cs (guaranteedBound cs)
  where
    findLargestNonRepresentable cs limit
      | limit >= toInteger (maxBound :: Int) = error "Indice fuori scala"
      | limit < 10000 = findWithBoolArray cs (fromInteger limit)
      | otherwise     = findWithBitVector cs (fromInteger limit)

    -- Versione STUArray Bool per limiti piccoli
    findWithBoolArray :: [Integer] -> Int -> Integer
    findWithBoolArray cs limitInt =
      let arr :: UArray Int Bool
          arr = runST $ do
            a <- newArray (0, limitInt) False :: ST s (STUArray s Int Bool)
            writeArray a 0 True
            forM_ (filter (<= toInteger limitInt) cs) $ \coin -> do
              let cVal = fromInteger coin
              forM_ [cVal .. limitInt] $ \j -> do
                prevOk <- readArray a (j - cVal)
                when prevOk $ writeArray a j True
            freeze a
      in case [toInteger j | j <- [limitInt, limitInt - 1 .. 0], not (arr ! j)] of
           (g:_) -> g
           []    -> -1

    -- Versione bit-packed STUArray Word8 (8 flag per byte) per limiti grandi
    findWithBitVector :: [Integer] -> Int -> Integer
    findWithBitVector cs limitInt = runST $ do
      let nWords = (limitInt `div` 8) + 1
      bitArr <- newArray (0, nWords - 1) (0 :: Word8) :: ST s (STUArray s Int Word8)
      setBitAt bitArr 0
      forM_ (filter (<= toInteger limitInt) cs) $ \coin -> do
        let cVal = fromInteger coin
        forM_ [cVal .. limitInt] $ \j -> do
          prevOk <- testBitAt bitArr (j - cVal)
          when prevOk $ setBitAt bitArr j
      findMaxGap bitArr limitInt
      where
        setBitAt :: STUArray s Int Word8 -> Int -> ST s ()
        setBitAt arr idx = do
          let (wIdx, bIdx) = idx `quotRem` 8
          w <- readArray arr wIdx
          writeArray arr wIdx (w .|. bit bIdx)

        testBitAt :: STUArray s Int Word8 -> Int -> ST s Bool
        testBitAt arr idx = do
          let (wIdx, bIdx) = idx `quotRem` 8
          w <- readArray arr wIdx
          return (testBit w bIdx)

        findMaxGap :: STUArray s Int Word8 -> Int -> ST s Integer
        findMaxGap arr idx
          | idx < 0   = return (-1)
          | otherwise = do
              ok <- testBitAt arr idx
              if not ok then return (toInteger idx) else findMaxGap arr (idx - 1)

-- | Verifica memoizzata (via monade ST) se n appartiene al semigruppo <coins>.
isRepresentable :: [Integer] -> Integer -> Bool
isRepresentable coins n
  | n < 0     = False
  | n == 0    = True
  | otherwise = runST $ do
      memoRef <- newSTRef Map.empty
      isRepST memoRef (normalizeCoins coins) n
  where
    isRepST :: STRef s (Map.Map Integer Bool) -> [Integer] -> Integer -> ST s Bool
    isRepST memoRef cs val
      | val < 0   = return False
      | val == 0  = return True
      | otherwise = do
          memo <- readSTRef memoRef
          case Map.lookup val memo of
            Just res -> return res
            Nothing  -> do
              res <- anyM (\c -> if c > val then return False
                                 else isRepST memoRef cs (val - c)) cs
              modifySTRef' memoRef (Map.insert val res)
              return res

    anyM :: Monad m => (a -> m Bool) -> [a] -> m Bool
    anyM _ []     = return False
    anyM p (x:xs) = do
      ok <- p x
      if ok then return True else anyM p xs

-- | Numero di Frobenius calcolato algebricamente dall'insieme di Apery Ap(S, a_1).
frobeniusSymbolic :: [Integer] -> Integer
frobeniusSymbolic = frobeniusRoundRobin

-- | Genere (numero di buchi |N \ S|) del semigruppo numerico <coins>
-- mediante la formula di Selmer: (1/a_1) * sum(Ap(S, a_1)) - (a_1 - 1)/2.
semigroupGenus :: [Integer] -> Integer
semigroupGenus coins =
  let cs = normalizeCoins coins
  in case cs of
    (1:_)  -> 0
    (a1:_) ->
      let ap = aperySet cs
      in (sum (Map.elems ap) `div` a1) - ((a1 - 1) `div` 2)
    []     -> error "Lista monete vuota"

-- | Criterio di Kunz: S e' simmetrico sse |N \ S| = (g(S) + 1) / 2.
isSymmetricSemigroup :: [Integer] -> Bool
isSymmetricSemigroup coins =
  let g = frobenius coins
      gen = semigroupGenus coins
  in g == -1 || (odd g && 2 * gen == g + 1)

-- | Misura il tempo CPU (in millisecondi) forzando la valutazione stretta.
timeIt :: a -> IO (a, Double)
timeIt expr = do
  start <- getCPUTime
  res   <- evaluate expr
  end   <- getCPUTime
  let ms = fromIntegral (end - start) / 1.0e9
  return (res, ms)

-- | Suite di test su casi canonici e avversariali.
testKnownCases :: IO ()
testKnownCases = do
  putStrLn "Verifica degli algoritmi su casi noti e avversariali:"
  forM_ cases $ \(coins, expected) -> do
    let rr = frobeniusRoundRobin coins
        sv = frobeniusSieve coins
        au = frobenius coins
        ok = rr == expected && sv == expected && au == expected
    putStrLn $ "  g" ++ show coins ++ " = " ++ show au
               ++ " (genere=" ++ show (semigroupGenus coins)
               ++ ", simm=" ++ show (isSymmetricSemigroup coins) ++ ")"
               ++ if ok then " [OK]" else " [ERRORE: atteso " ++ show expected ++ "]"
    unless ok $ error "Test di Frobenius fallito"
  where
    cases =
      [ ([4, 6, 9], 11)
      , ([101, 102, 103], 5049)
      , ([2, 3], 1)
      , ([3, 5], 7)
      , ([7, 11], 59)
      , ([3, 5, 7], 4)
      , ([6, 9, 20], 43)
      , ([11, 13, 15], 64)
      , ([3, 5, 6], 7)
      , ([3, 11, 14], 19)
      , ([11, 13, 15, 17, 19], 42)
      , ([31, 41, 59, 26, 53], 148)
      , ([101, 103, 107, 109], 2624)
      ]

-- | Confronto prestazionale tra Round-Robin e Crivello ST.
benchmarkAlgorithms :: [Integer] -> IO ()
benchmarkAlgorithms coins = do
  putStrLn $ "Benchmarking per " ++ show coins ++ ":"
  (rRR, tRR) <- timeIt (frobeniusRoundRobin coins)
  (rSV, tSV) <- timeIt (frobeniusSieve coins)
  printf "  Round-Robin : g = %d (%.3f ms)\n" rRR tRR
  printf "  Crivello ST : g = %d (%.3f ms)\n" rSV tSV
  unless (rRR == rSV) $
    error "Discrepanza tra Round-Robin e Crivello ST"

-- | Punto di ingresso dimostrativo.
main :: IO ()
main = do
  putStrLn "Risolutore del Problema di Frobenius (Haskell)"
  putStrLn "=============================================="
  testKnownCases
  putStrLn ""
  benchmarkAlgorithms [3, 5, 7]
  benchmarkAlgorithms [6, 9, 20]
  benchmarkAlgorithms [31, 41, 59, 26, 53]
  benchmarkAlgorithms [101, 103, 107, 109]
