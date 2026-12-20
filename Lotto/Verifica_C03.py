"""Verifica indipendente di C03. Python >= 3.9, sola libreria standard."""
from collections import Counter
from itertools import combinations, permutations, product, combinations_with_replacement

def verifica(cond):
    if not cond:
        raise ValueError("Verifica fallita")

def punti(s):
    return frozenset(map(int, s))

def immagine(b, perm):
    return frozenset(perm[i] for i in b)

def famiglia(s):
    return tuple(map(punti, s.split()))

U = frozenset(range(10))
B = famiglia('01248 01358 02348 02679 12358 13679 45679')
G = [(1,0,3,2,5,4,6,7,8,9), (2,3,0,1,4,5,7,6,8,9)]
orbite = []
for seme in [B[0], B[3], B[6]]:
    orb = {seme}
    while True:
        nuovo = orb | {immagine(b, g) for b in orb for g in G}
        if nuovo == orb:
            break
        orb = nuovo
    orbite.append(orb)
verifica(list(map(len, orbite)) == [4,2,1] and set.union(*orbite) == set(B))
privati = Counter()
ist = Counter()
for p in map(frozenset, combinations(U,4)):
    cop = [b for b in B if len(b & p) >= 3]
    verifica(cop == [b for b in B if len((U-b) & (U-p)) >= 4])
    ist[len(cop)] += 1
    if len(cop) == 1:
        privati[cop[0]] += 1
verifica(ist == {1:84,2:84,3:35,4:7})
for b,p in zip(B,famiglia('0146 0156 0346 0256 1256 1346 0456')):
    verifica([x for x in B if len(x&p)>=3] == [b])
print("Molteplicita",ist,"privati", [privati[b] for b in B])
print("Intersezioni",Counter(len(b&c) for b,c in combinations(B,2)))
print("Repliche", [sum(i in b for b in B) for i in sorted(U)])
# Ogni automorfismo preserva le classi di replica.
A = (0,1,2,3,8)
D = (4,5,6,7,9)
aut = []
for a,d in product(permutations(A), permutations(D)):
    u = dict(zip(A+D,a+d))
    if all(immagine(b,u) in B for b in B):
        aut.append(u)
verifica(len(aut) == 48)
verifica([privati[b] for b in B] == [9,9,9,12,9,12,24])
verifica(Counter(len(b&c) for b,c in combinations(B,2)) == {1:8,2:4,3:7,4:2})
verifica([sum(i in b for b in B) for i in sorted(U)] == [4,4,4,4,3,3,3,3,4,3])
print("Aut", len(aut), "orbite sui blocchi",
      [sorted({B.index(immagine(b,u))+1 for u in aut}) for b in B])
# Dividiamo in due le occorrenze secondo la presenza di 1.
# Le triple con 1 danno coppie su J, quelle senza 1 i complementi
# in J di altre coppie. I due supporti sono disgiunti e hanno gradi
# uguali. Nessun limite imposto alle molteplicita.
J = frozenset(range(2,7))
E = list(map(frozenset, combinations(J,2)))
def firma(t):
    return tuple(sorted(sum(1<<i for i in s) for s in t))
for q,righe in [(8,['123 123 145 145 246 246 356 356',
                    '123 123 145 145 246 256 346 356',
                    '123 123 146 156 245 256 345 346']),
                (10,['123 134 145 156 126 356 346 246 245 235',
                     '123 123 124 156 156 246 256 345 345 346'])]:
    gruppi = {}
    for h in combinations_with_replacement(E,q//2):
        gradi = tuple(sum(i in e for e in h) for i in sorted(J))
        gruppi.setdefault(gradi, []).append(h)
    esatti = set()
    for lista in gruppi.values():
        for h,k in product(lista,repeat=2):
            if set(h).isdisjoint(k):
                t = [e|{1} for e in h]+[J-e for e in k]
                esatti.add(firma(t))
    catalogo = set()
    for r in righe:
        t = famiglia(r)
        orb = {firma(immagine(b,(0,)+s) for b in t)
               for s in permutations(range(1,7))}
        verifica(catalogo.isdisjoint(orb))
        catalogo.update(orb)
        n = sum(all(sum(i in s for s in c)==2 for i in range(1,7))
                for c in combinations(t,4))
        verifica(n>0)
        print(q, "orbita",len(orb),"quaterne bilanciate",n)
    verifica(esatti == catalogo)
    print(q, "totale",len(esatti))
