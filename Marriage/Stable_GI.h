/*************************************************************************
**************************************************************************
**                                                                      **
**  PROGRAMMA......:  Stable_GI.h                                       **
**  AUTORE.........:  M.A.W. 1968                                       **
**  LICENZA........:  Public Domain                                     **
**  DATA...........:  31/mar/2020 (rev. 18/dic/2026)                    **
**  VERSIONE.......:  1.1                                               **
**                                                                      **
**  Descrizione....:  Header per Stable_GI.c: algoritmo esteso di       **
**                    Gusfield & Irving per i matrimoni stabili.        **
**                    ISO C89/C90 conforme, portabile 32/64 bit.        **
**                                                                      **
**************************************************************************
*************************************************************************/
#ifndef STABLE_GI_H
#define STABLE_GI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#ifdef TEST
 #define DATAFILE "GI_data1.h"
#endif

/*
** Specifica il file dati da usare.
*/
#ifndef DATAFILE
 #define DATAFILE "GI_data32.h"
#endif
#include DATAFILE

#define BLANK         (0xFFU)
#define SIZE_LIMIT    9U
#define BUFF_SIZE     128U
#define STACK_SIZE    (2U * PROBLEM_SIZE)
#define MAX_ROTATIONS ((PROBLEM_SIZE * (PROBLEM_SIZE - 1U)) / 2U)

#define mFIRST(m) SM.mPref[(m)].first->next->val
#define wFIRST(w) SM.wPref[(w)].first->next->val
#define SECOND(m) SM.mPref[(m)].first->next->next->val
#define NEXT(m)   SM.wPref[SM.mPref[(m)].first->next->next->val].first->prev->val

#define H_SEP_STAR "****************************************************************"
#define H_SEP_LINE "----------------------------------------------------------------"

/*
** L'array delle soluzioni e le liste delle preferenze impiegano byte
** (unsigned char) con sentinella BLANK = 0xFF, gestendo istanze fino a
** 254 x 254. Gli indici delle rotazioni (label_t), gli in-degree e la
** coda FIFO usano size_t per evitare troncamenti oltre 255 rotazioni.
*/
typedef unsigned char       marriage_t;
typedef size_t              label_t;
typedef unsigned char       byte_t;
typedef enum { FALSE = 0, TRUE = 1 } boole_t;

/* Nodo della lista dinamica doppiamente concatenata circolare (DLL) */
typedef struct node {
    struct node *next;
    struct node *prev;
    marriage_t   val;
} node_t;

/* Nodo header di lista, per ogni persona P */
typedef struct {
    node_t *first;
    byte_t  total;
} head_t;

/* Nodo delle liste secondarie statiche (per la costruzione di G_) */
typedef struct {
    marriage_t val;
    label_t    label;
    byte_t     type;
} snode_t;

/* Nodo della lista delle rotazioni Rho */
typedef struct rnode {
    marriage_t m, w;
} rnode_t;

/************************************************************************/
/************************************************************************/

/* Dati condivisi a livello di modulo */
struct
{
    /*
    ** Dimensione del problema e puntatore al memory pool contiguo
    */
    size_t  size;
    node_t *pool;

    /*
    ** Soluzioni estremali man-optimal SM0 e woman-optimal SMz
    */
    marriage_t M_Optimal[PROBLEM_SIZE];
    marriage_t F_Optimal[PROBLEM_SIZE];

    /* Soluzione corrente */
    marriage_t Solution[PROBLEM_SIZE];

    /*
    ** Array delle preferenze: ad ogni persona corrisponde una DLL circolare.
    ** Ciascuna locazione risulta accessibile in O(1), e anche la
    ** cancellazione e' realizzata in O(1) tramite dancing links.
    */
    head_t mPref[PROBLEM_SIZE];
    head_t wPref[PROBLEM_SIZE];

    /*
    ** Array delle preferenze: reverse lookup per uomini e donne.
    ** Rendono possibile l'accesso diretto in O(1).
    */
    node_t *mRank[PROBLEM_SIZE][PROBLEM_SIZE];
    node_t *wRank[PROBLEM_SIZE][PROBLEM_SIZE];

    /*
    ** Array secondari delle preferenze (+1 per la sentinella BLANK),
    ** utilizzati unicamente per la costruzione del grafo G_ delle rotazioni.
    */
    snode_t smPref[PROBLEM_SIZE][PROBLEM_SIZE + 1];
    snode_t swPref[PROBLEM_SIZE][PROBLEM_SIZE + 1];

    size_t  smRank[PROBLEM_SIZE][PROBLEM_SIZE];
    size_t  swRank[PROBLEM_SIZE][PROBLEM_SIZE];

    /*
    ** Matrice binaria delle coppie stabili.
    */
    boole_t StableCouples[PROBLEM_SIZE][PROBLEM_SIZE];

    /*
    ** Array delle rotazioni (l'ultima colonna conserva la lunghezza).
    */
    rnode_t Rho[MAX_ROTATIONS][PROBLEM_SIZE + 1];
    size_t  TotalRho;

    /*
    ** Matrice di adiacenza e in-degree di ciascuna rotazione in G_.
    */
    boole_t **AdjMatrix;
    size_t   *Indegree;

    /*
    ** Coda FIFO delle rotazioni esposte (contiene indici in Rho[][]).
    */
    size_t *Exp_rho;
    size_t  Q_top, Q_bottom;

    /* Totalizzatore delle soluzioni stabili. */
    size_t soln_cnt;

    /* Stack LIFO con array booleano di appartenenza O(1) */
    marriage_t Stack[STACK_SIZE];
    boole_t    b_stack[STACK_SIZE];
    size_t     stk_ptr;
} SM;

/************************************************************************/
/************************************************************************/
boole_t    InitData(void);
boole_t    AllocData(void);
void       FreeData(void);
boole_t    BuildGraph(void);
boole_t    IsInStack(const marriage_t d);
marriage_t Top(void);
marriage_t Pop(void);
void       Push(const marriage_t d);
void       DisplayPrefs(void);
void       DisplayRotations(void);
void       DisplayStableCouples(void);
void       DisplaySolution(const marriage_t sol[PROBLEM_SIZE], const char *label);
void       DuplicateData(void);
void       Delete(const marriage_t m, const marriage_t w);
void       FindGSLists(void);
void       FindRotations(void);
void       GetStableMatchings(void);
/************************************************************************/
/************************************************************************/
#endif /* STABLE_GI_H */
