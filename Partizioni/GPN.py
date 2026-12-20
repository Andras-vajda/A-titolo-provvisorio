#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
GPN.py -- Funzione di partizione P(n) tramite matrice di Toeplitz
(metodo di Malenfant, 2011). Versione Python 3 auditata.
"""
import numpy as np
from scipy.linalg import det, toeplitz

def penta(n: int) -> int:
    """Restituisce l'n-esimo numero pentagonale generalizzato (n in Z)."""
    return n * (3 * n - 1) // 2

def gpn(idx: int) -> int:
    """Restituisce il (idx+1)-esimo GPN positivo: 1, 2, 5, 7, 12, ..."""
    if idx < 0:
        return 0
    if idx % 2 == 0:
        return penta(idx // 2 + 1)
    return penta(-(idx // 2 + 1))

def gpn_sign(idx: int) -> int:
    """Segno (-1)^{|m|+1} associato al GPN di indice idx (0-based)."""
    return -1 if (idx % 4 in (2, 3)) else 1

def partition_function(n: int) -> int:
    """Stima P(n) come determinante della matrice di Toeplitz n x n."""
    if n < 0:
        raise ValueError("n deve essere non negativo")
    if n == 0:
        return 1
    C = np.zeros(n, dtype=float)
    R = np.zeros(n, dtype=float)
    R[0] = 1.0
    if n > 1:
        R[1] = -1.0

    i = 0
    while True:
        g = gpn(i)
        if g > n:
            break
        C[g - 1] = gpn_sign(i)
        i += 1

    # Risultato esatto garantito se l'errore assoluto e' minore di 1/2.
    return int(round(det(toeplitz(C, R))))

if __name__ == "__main__":
    while True:
        try:
            n = int(input("Immettere il valore di n (minimo 3): "))
            if n > 2:
                break
        except ValueError:
            print("Valore non numerico: ripetere l'input...")
    print(f"P({n}) = {partition_function(n)}")
