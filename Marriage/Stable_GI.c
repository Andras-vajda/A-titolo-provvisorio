/*************************************************************************
**************************************************************************
**                                                                      **
**  PROGRAMMA......:  Stable_GI.c                                       **
**  AUTORE.........:  M.A.W. 1968                                       **
**  LICENZA........:  Public Domain                                     **
**  DATA...........:  31/mar/2020 (rev. 18/dic/2026)                    **
**  VERSIONE.......:  1.1                                               **
**                                                                      **
**  Descrizione....:  Originale implementazione didattica dell'algoritmo**
**                    di Gusfield & Irving per l'enumerazione esaustiva **
**                    delle soluzioni stabili del problema SM.          **
**                                                                      **
**  Revisione 1.1..:  Conformita' rigorosa ISO C89/C90 (-pedantic),     **
**                    correzione guardia cortocircuito in FindRotations,**
**                    +1 sentinella su smPref/swPref, guardia coppie    **
**                    fisse in BuildGraph, indici rotazioni size_t,     **
**                    buffer sicuro in GetStableMatchings e FreeData(). **
**                                                                      **
**************************************************************************
*************************************************************************/

#include "Stable_GI.h"

/************************************************************************/
/*
** Top(): restituisce il valore in cima allo stack LIFO, senza
** rimuoverlo.
*/
marriage_t Top(void)
{
    marriage_t retval = (marriage_t)BLANK;

    if (SM.stk_ptr > 0U) {
        retval = SM.Stack[SM.stk_ptr - 1U];
    }

    return retval;
}
/************************************************************************/
/*
** IsInStack(): restituisce TRUE se il valore d risulta presente
** sullo stack LIFO.
*/
boole_t IsInStack(const marriage_t d)
{
    boole_t retval = FALSE;

    if ((size_t)d < STACK_SIZE) {
        retval = SM.b_stack[d];
    }
    return retval;
}
/************************************************************************/
/*
** Pop(): restituisce il valore in cima allo stack LIFO.
*/
marriage_t Pop(void)
{
    marriage_t retval = (marriage_t)BLANK;

    if (SM.stk_ptr > 0U) {
        retval = SM.Stack[--SM.stk_ptr];
        SM.b_stack[retval] = FALSE;
    }

    return retval;
}
/************************************************************************/
/*
** Push(): salva il valore d sullo stack LIFO.
*/
void Push(const marriage_t d)
{
    if (SM.stk_ptr < STACK_SIZE) {
        SM.b_stack[d] = TRUE;
        SM.Stack[SM.stk_ptr++] = d;
    }
}
/************************************************************************/
/*
** DisplayPrefs(): stampa a video le liste di preferenze.
** Funzione strettamente esemplificativa, limitata ad esempi di
** dimensione n <= SIZE_LIMIT (n < 10).
*/
void DisplayPrefs(void)
{
    size_t i, j;
    node_t *p;
    char buff[BUFF_SIZE];

    if (SM.size > SIZE_LIMIT) {
        printf("***** Dimensione del problema: %lu\n",
               (unsigned long)SM.size);
        return;
    }

    memset(buff, ' ', BUFF_SIZE - 1U);
    buff[BUFF_SIZE - 1U] = '\0';

    puts("***** Uomini              Donne");
    for (i = 0U; i < SM.size; ++i) {
        j = 0U;
        p = SM.mPref[i].first->next;
        printf("**%2lu:", (unsigned long)(i + 1U));
        while (p != SM.mPref[i].first) {
            sprintf(buff + j, "%2u", (unsigned int)(p->val + 1U));
            p = p->next;
            j += 2U;
        }
        buff[j] = ' ';

        j = 20U;
        p = SM.wPref[i].first->next;
        while (p != SM.wPref[i].first) {
            sprintf(buff + j, "%2u", (unsigned int)(p->val + 1U));
            p = p->next;
            j += 2U;
        }
        puts(buff);
        memset(buff, ' ', BUFF_SIZE - 1U);
        buff[BUFF_SIZE - 1U] = '\0';
    }
}
/************************************************************************/
/*
** DisplayRotations(): stampa a video l'elenco delle rotazioni rho.
*/
void DisplayRotations(void)
{
    size_t i, j;

    puts("***** Elenco delle rotazioni:");

    for (i = 0U; i < SM.TotalRho; ++i) {
        printf("rho%lu: (%u,%u)",
               (unsigned long)i,
               (unsigned int)(SM.Rho[i][0].m + 1U),
               (unsigned int)(SM.Rho[i][0].w + 1U));
        for (j = 1U; j < (size_t)SM.Rho[i][SM.size].m; ++j) {
            printf(",(%u,%u)",
                   (unsigned int)(SM.Rho[i][j].m + 1U),
                   (unsigned int)(SM.Rho[i][j].w + 1U));
        }
        puts("");
    }
}
/************************************************************************/
/*
** DisplayStableCouples(): stampa la matrice binaria delle coppie
** stabili, a scopo puramente illustrativo.
*/
void DisplayStableCouples(void)
{
    size_t i, j;

    puts(H_SEP_STAR);
    puts("Matrice delle coppie stabili (m,w)");
    puts(H_SEP_STAR);
    printf("     ");
    for (i = 0U; i < SM.size; ++i) {
        printf("%2lu", (unsigned long)(i + 1U));
    }
    printf(" <- Donne\n");

    for (i = 0U; i < SM.size; ++i) {
        printf("**%2lu:", (unsigned long)(i + 1U));
        for (j = 0U; j < SM.size; ++j) {
            printf("%2u", (unsigned int)SM.StableCouples[i][j]);
        }
        puts("");
    }

    puts(H_SEP_STAR);
}
/************************************************************************/
/*
** DisplaySolution(): stampa a video una soluzione stabile SM_n come
** permutazione 1-line delle donne nella lista W.
*/
void DisplaySolution(const marriage_t sol[PROBLEM_SIZE], const char *label)
{
    size_t i;

    printf("%s%u", label, (unsigned int)(sol[0] + 1U));
    for (i = 1U; i < SM.size; ++i) {
        printf(",%u", (unsigned int)(sol[i] + 1U));
    }
    puts("");
}
/************************************************************************/
/*
** InitData(): inizializza le strutture dati e alloca in un singolo
** blocco contiguo (memory pool) i 2*n*(n+1) nodi delle liste delle
** preferenze, consentendo accesso diretto, reverse lookup e
** cancellazione in O(1).
*/
boole_t InitData(void)
{
    size_t i, j;
    node_t *p;
    size_t size;

    if ((PROBLEM_SIZE < 2U) || (PROBLEM_SIZE >= BLANK)) {
        fputs("Dimensione PROBLEM_SIZE fuori intervallo [2..254]!\n", stderr);
        return FALSE;
    }

    SM.size      = PROBLEM_SIZE;
    SM.pool      = NULL;
    SM.AdjMatrix = NULL;
    SM.Indegree  = NULL;
    SM.Exp_rho   = NULL;
    SM.stk_ptr   = 0U;
    SM.soln_cnt  = 1U;
    SM.TotalRho  = 0U;
    SM.Q_top     = 0U;
    SM.Q_bottom  = 0U;

    size = 2U * (SM.size + 1U) * SM.size * sizeof(node_t);

    SM.pool = (node_t *)malloc(size);
    if (NULL == SM.pool) {
        fputs("Errore di allocazione array delle preferenze!\n", stderr);
        return FALSE;
    }
    p = SM.pool;

    /* Prepara le liste di preferenza maschili */
    for (i = 0U; i < SM.size; ++i) {
        /* Nodo dummy in testa alla lista */
        SM.mPref[i].total = (byte_t)SM.size;
        SM.mPref[i].first = p;
        p->val  = (marriage_t)BLANK;
        p->next = p + 1;
        ++p;

        for (j = 0U; j < SM.size; ++j) {
            marriage_t w = (marriage_t)M_choice[i][j];
            SM.mRank[i][w] = p;
            p->val  = w;
            p->prev = p - 1;
            p->next = p + 1;
            ++p;
        }
        /*
        ** L'ultimo nodo punta circolarmente al nodo dummy di testa.
        ** In questo modo, il nodo dummy punta all'ultimo nodo.
        */
        (p - 1)->next = SM.mPref[i].first;
        SM.mPref[i].first->prev = p - 1;
    }

    /* Prepara le liste di preferenza femminili */
    for (i = 0U; i < SM.size; ++i) {
        /* Nodo dummy in testa alla lista */
        SM.wPref[i].total = (byte_t)SM.size;
        SM.wPref[i].first = p;
        p->val  = (marriage_t)BLANK;
        p->next = p + 1;
        ++p;

        for (j = 0U; j < SM.size; ++j) {
            marriage_t m = (marriage_t)F_choice[i][j];
            SM.wRank[i][m] = p;
            p->val  = m;
            p->prev = p - 1;
            p->next = p + 1;
            ++p;
        }
        /*
        ** L'ultimo nodo punta circolarmente al nodo dummy di testa.
        ** In questo modo, il nodo dummy punta all'ultimo nodo.
        */
        (p - 1)->next = SM.wPref[i].first;
        SM.wPref[i].first->prev = p - 1;
    }

    return TRUE;
}
/************************************************************************/
/*
** DuplicateData(): salva le GS-lists in formato statico semplificato
** per la costruzione del grafo G_ (non servono cancellazioni in Fase 3).
*/
void DuplicateData(void)
{
    size_t i, j;
    node_t *p;

    /*
    ** Aggiorna la lista secondaria delle preferenze maschili
    ** e la relativa LUT.
    */
    for (i = 0U; i < SM.size; ++i) {
        p = SM.mPref[i].first->next;
        j = 0U;
        do {
            SM.smPref[i][j].val   = p->val;
            SM.smPref[i][j].label = 0U;
            SM.smPref[i][j].type  = 0U;
            if (p->val != (marriage_t)BLANK) {
                SM.smRank[i][p->val] = j;
            }
            ++j;
            p = p->next;
        } while (p != SM.mPref[i].first->next);
        /*
        ** Con questo idioma copia implicitamente anche il BLANK
        ** usato come terminatore (garantito entro SM.size + 1 celle).
        */
    }

    /*
    ** Aggiorna la lista secondaria delle preferenze femminili
    ** e la relativa LUT.
    */
    for (i = 0U; i < SM.size; ++i) {
        p = SM.wPref[i].first->next;
        j = 0U;
        do {
            SM.swPref[i][j].val   = p->val;
            SM.swPref[i][j].label = 0U;
            SM.swPref[i][j].type  = 0U;
            if (p->val != (marriage_t)BLANK) {
                SM.swRank[i][p->val] = j;
            }
            ++j;
            p = p->next;
        } while (p != SM.wPref[i].first->next);
    }
}
/************************************************************************/
/*
** AllocData(): effettua le poche allocazioni dinamiche dimensionate
** sul numero effettivo SM.TotalRho di nodi di G_ (ignoto a priori).
*/
boole_t AllocData(void)
{
    size_t i, row, col;
    boole_t *ptr;

    row = SM.TotalRho;
    col = row;

    if (0U == row) {
        return TRUE;
    }

    /* Alloca la matrice di adiacenza per G_. */
    SM.AdjMatrix = (boole_t **)malloc(row * sizeof(boole_t *));
    if (NULL == SM.AdjMatrix) {
        fputs("Errore di allocazione base array!\n", stderr);
        return FALSE;
    }

    ptr = (boole_t *)calloc(row * col, sizeof(boole_t));
    if (NULL == ptr) {
        fputs("Errore di allocazione matrice di adiacenza!\n", stderr);
        free(SM.AdjMatrix);
        SM.AdjMatrix = NULL;
        return FALSE;
    }

    for (i = 0U; i < row; ++i) {
        SM.AdjMatrix[i] = ptr;
        ptr += col;
    }

    /*
    ** Alloca l'array per gli Indegree di ogni rotazione in G_ e
    ** la coda FIFO delle rotazioni esposte.
    */
    SM.Indegree = (size_t *)calloc(row, sizeof(size_t));
    if (NULL == SM.Indegree) {
        fputs("Errore di allocazione array Indegree!\n", stderr);
        return FALSE;
    }

    SM.Exp_rho = (size_t *)calloc(row, sizeof(size_t));
    if (NULL == SM.Exp_rho) {
        fputs("Errore di allocazione coda Exp_rho!\n", stderr);
        return FALSE;
    }

    return TRUE;
}
/************************************************************************/
/*
** FreeData(): rilascia in ordine sicuro tutte le risorse dinamiche.
*/
void FreeData(void)
{
    if (NULL != SM.Exp_rho) {
        free(SM.Exp_rho);
        SM.Exp_rho = NULL;
    }
    if (NULL != SM.Indegree) {
        free(SM.Indegree);
        SM.Indegree = NULL;
    }
    if (NULL != SM.AdjMatrix) {
        free(SM.AdjMatrix[0]);
        free(SM.AdjMatrix);
        SM.AdjMatrix = NULL;
    }
    if (NULL != SM.pool) {
        free(SM.pool);
        SM.pool = NULL;
    }
}
/************************************************************************/
/************************************************************************/
/*
** Delete(m, w): cancella m dalla lista di w, e viceversa, in tempo O(1).
*/
void Delete(const marriage_t m, const marriage_t w)
{
    node_t *p;

#ifdef DEBUG
    fprintf(stderr, "> Delete(%u,%u)\n", (unsigned int)m, (unsigned int)w);
#endif

    /* Cancella la donna w dalla lista di m (dancing links di Knuth) */
    p = SM.mRank[m][w];
    SM.mPref[m].total = (byte_t)(SM.mPref[m].total - 1U);
    p->prev->next = p->next;
    p->next->prev = p->prev;

    /* Cancella l'uomo m dalla lista di w */
    p = SM.wRank[w][m];
    SM.wPref[w].total = (byte_t)(SM.wPref[w].total - 1U);
    p->prev->next = p->next;
    p->next->prev = p->prev;
}
/************************************************************************/
/************************************************************************/
/*
** FindGSLists(): algoritmo di Gale & Shapley esteso (EGS) in doppio
** passaggio; produce M_Optimal (SM0), F_Optimal (SMz) e GS-lists.
*/
void FindGSLists(void)
{
    node_t *p;
    size_t i;
    marriage_t w0, w2, m0, m2;

    for (i = 0U; i < SM.size; ++i) {
        Push((marriage_t)i);
        SM.Solution[i]  = (marriage_t)BLANK;
        SM.F_Optimal[i] = (marriage_t)BLANK;
    }

    /* Primo passaggio: produce le MGS-lists e la soluzione man-optimal */
    while (SM.stk_ptr > 0U) {
        m0 = Pop();
        w0 = mFIRST(m0);
        m2 = SM.Solution[w0];

        if ((marriage_t)BLANK != m2) {
            Push(m2);
        }

        /* Aggiorna lookup temporaneo e soluzione man-optimal */
        SM.Solution[w0]  = m0;
        SM.M_Optimal[m0] = w0;

        /*
        ** Cancella tutte le coppie instabili formate con gli uomini
        ** "a destra" di m0 nella lista di w0.
        */
        p = SM.wPref[w0].first->prev;
        m2 = p->val;
        while (m2 != m0) {
            Delete(m2, w0);
            p = p->prev;
            m2 = p->val;
        }
    }

    for (i = 0U; i < SM.size; ++i) {
        Push((marriage_t)i);
    }

    /*
    ** Secondo passaggio: produce SMz e le GS-lists invertendo i
    ** proponenti e usando le MGS-lists come input.
    */
    while (SM.stk_ptr > 0U) {
        w0 = Pop();
        m0 = wFIRST(w0);
        w2 = SM.F_Optimal[m0];

        if ((marriage_t)BLANK != w2) {
            Push(w2);
        }

        SM.F_Optimal[m0] = w0;

        /*
        ** Cancella tutte le coppie instabili formate con le donne
        ** "a destra" di w0 nella lista di m0.
        */
        p = SM.mPref[m0].first->prev;
        w2 = p->val;
        while (w2 != w0) {
            Delete(m0, w2);
            p = p->prev;
            w2 = p->val;
        }
    }

    /*
    ** Aggiorna la matrice delle coppie stabili con le coppie in SMz.
    */
    for (i = 0U; i < SM.size; ++i) {
        SM.StableCouples[i][SM.F_Optimal[i]] = TRUE;
    }

    /*
    ** Salva le liste secondarie destinate alla creazione del grafo G_.
    ** MINIMAL-DIFFERENCES (Fase 2) modifica le liste primarie lungo una
    ** catena massimale da SM0 a SMz, ma la Fase 3 richiede le GS-lists
    ** intatte cosi' come prodotte al termine della Fase 1.
    */
    DuplicateData();
}
/************************************************************************/
/************************************************************************/
/*
** FindRotations(): ricerca tutte le rotazioni percorrendo una catena
** massimale di TSM (algoritmo MINIMAL-DIFFERENCES).
*/
void FindRotations(void)
{
    /* Buffer temporaneo per l'estrazione della rotazione corrente */
    rnode_t Rho[PROBLEM_SIZE];

    marriage_t m0 = 0U;
    size_t rotation = 0U;

    while ((size_t)m0 < SM.size) {
#ifdef VERBOSE
        DisplaySolution(SM.Solution, "> ## ");
#endif
        /*
        ** Ricerca l'uomo con indice minore che cambia partner tra
        ** la soluzione attuale e quella woman-optimal.
        */
        if (SM.stk_ptr == 0U) {
            while (((size_t)m0 < SM.size) &&
                   (SM.Solution[m0] == SM.F_Optimal[m0])) {
                ++m0;
            }
            if ((size_t)m0 < SM.size) {
                Push(m0);
            }
        }

        if (SM.stk_ptr > 0U) {
            size_t i, j;
            size_t idx = SM.size;
            marriage_t m1, m2;

            m1 = NEXT(Top());

            while (!IsInStack(m1)) {
                Push(m1);
                m1 = NEXT(m1);
            }

            /* Estrae la rotazione dallo stack LIFO senza underflow */
            do {
                m2 = Pop();
                --idx;
                Rho[idx].m = m2;
                Rho[idx].w = mFIRST(m2);
            } while (m1 != m2);

            /* Salva la rotazione corrente rho_n */
            for (j = 0U, i = idx; i < SM.size; ++i, ++j) {
                SM.Rho[rotation][j].m = Rho[i].m;
                SM.Rho[rotation][j].w = Rho[i].w;
                SM.StableCouples[Rho[i].m][Rho[i].w] = TRUE;
            }

            /* Memorizza la lunghezza di rho_n nella colonna riservata */
            SM.Rho[rotation][SM.size].m = (marriage_t)j;

            /*
            ** Applica la rotazione appena trovata per passare alla
            ** soluzione successiva lungo la catena massimale, e
            ** aggiorna contestualmente le liste di preferenza ridotte.
            */
            for (i = 0U; i < j; ++i) {
                node_t *p;
                marriage_t w0 = SM.Rho[rotation][(i + 1U) % j].w;

                /* Aggiorna la soluzione corrente con la nuova coppia */
                SM.Solution[SM.Rho[rotation][i].m] = w0;

                /* Aggiorna le liste di preferenza ridotte */
                p = SM.wPref[w0].first->prev;
                m1 = p->val;
                while (m1 != SM.Rho[rotation][i].m) {
                    Delete(m1, w0);
                    p = p->prev;
                    m1 = p->val;
                }
            }
            ++rotation;
        }
    }
    SM.TotalRho = rotation;
}
/************************************************************************/
/************************************************************************/
/*
** BuildGraph(): costruzione del grafo sparso G_ tramite matrice di
** adiacenza. Opera sulle GS-lists statiche salvate prima della Fase 2.
*/
boole_t BuildGraph(void)
{
    size_t i, j, p;
    size_t n_rho;
    marriage_t m0, m1, w0;
    boole_t *nodes;

    if (0U == SM.TotalRho) {
        SM.Q_top    = 0U;
        SM.Q_bottom = 0U;
        return TRUE;
    }

    /* Marca i nodi di tipo 1 con le coppie presenti in ciascuna rotazione */
    for (i = 0U; i < SM.TotalRho; ++i) {
        n_rho = (size_t)SM.Rho[i][SM.size].m;
        for (j = 0U; j < n_rho; ++j) {
            m0 = SM.Rho[i][j].m;
            w0 = SM.Rho[i][j].w;
            p  = SM.smRank[m0][w0];
            SM.smPref[m0][p].label = (label_t)i;
            SM.smPref[m0][p].type  = 1U;
        }
    }

    /* Marca i nodi di tipo 2 con le coppie eliminate implicitamente */
    for (i = 0U; i < SM.TotalRho; ++i) {
        n_rho = (size_t)SM.Rho[i][SM.size].m;
        for (j = 0U; j < n_rho; ++j) {
            size_t k;
            m0 = SM.Rho[i][j].m;
            w0 = SM.Rho[i][(j + 1U) % n_rho].w;
            m1 = SM.Rho[i][(j + 1U) % n_rho].m;
            k  = SM.swRank[w0][m0] + 1U;

            while (SM.swPref[w0][k].val != m1) {
                m0 = SM.swPref[w0][k].val;
                p  = SM.smRank[m0][w0];
                SM.smPref[m0][p].label = (label_t)i;
                SM.smPref[m0][p].type  = 2U;
                ++k;
            }
        }
    }

    nodes = (boole_t *)malloc(SM.TotalRho * sizeof(boole_t));
    if (NULL == nodes) {
        fputs("Errore di allocazione array nodes[]!\n", stderr);
        return FALSE;
    }

    /*
    ** Costruisce il grafo orientato sparso G_ usando la matrice di adiacenza.
    */
    for (i = 0U; i < SM.size; ++i) {
        label_t rho0;

        /* Salta gli uomini appartenenti a coppie fisse (nessuna rotazione) */
        if (SM.smPref[i][0].type != 1U) {
            continue;
        }

        rho0 = SM.smPref[i][0].label;

        /* Inizializza l'array delle occorrenze per la riga i */
        for (j = 0U; j < SM.TotalRho; ++j) {
            nodes[j] = FALSE;
        }

        nodes[rho0] = TRUE;
        j = 1U;

        while (SM.smPref[i][j].val != (marriage_t)BLANK) {
            label_t lbl = SM.smPref[i][j].label;

            switch (SM.smPref[i][j].type) {
                case 1U:
#ifdef DEBUG
                    fprintf(stderr, "** Type 1 edge: %lu->%lu\n",
                            (unsigned long)rho0, (unsigned long)lbl);
#endif
                    SM.AdjMatrix[rho0][lbl] = TRUE;
                    nodes[lbl] = TRUE;
                    rho0 = lbl;
                    break;

                case 2U:
                    /*
                    ** Controlla se esiste gia' sulla riga un nodo con la
                    ** medesima label: in caso affermativo ignora questo
                    ** nodo di tipo 2 (Gusfield & Irving, pag. 113).
                    ** Questa regola riduce G a G_ garantendo outdegree < n.
                    */
                    if (nodes[lbl] == FALSE) {
#ifdef DEBUG
                        fprintf(stderr, "** Type 2 edge: %lu->%lu\n",
                                (unsigned long)lbl, (unsigned long)rho0);
#endif
                        SM.AdjMatrix[lbl][rho0] = TRUE;
                        nodes[lbl] = TRUE;
                    }
                    break;

                default:
                    break;
            }
            ++j;
        }
    }

    free(nodes);

    /*
    ** Popola gli Indegree e la coda FIFO delle rotazioni esposte in SM0
    ** (caratterizzate da in-degree zero).
    */
    SM.Q_top    = 0U;
    SM.Q_bottom = 0U;
    for (i = 0U; i < SM.TotalRho; ++i) {
        size_t c;
        SM.Indegree[i] = 0U;
        for (c = 0U; c < SM.TotalRho; ++c) {
            SM.Indegree[i] += (size_t)SM.AdjMatrix[c][i];
        }

        if (0U == SM.Indegree[i]) {
            SM.Exp_rho[SM.Q_bottom++] = i;
        }
    }

    printf("Matrice di adiacenza %lux%lu del grafo G_:\n",
           (unsigned long)SM.TotalRho, (unsigned long)SM.TotalRho);
    for (i = 0U; i < SM.TotalRho; ++i) {
        for (j = 0U; j < SM.TotalRho; ++j) {
            printf("%2u", (unsigned int)SM.AdjMatrix[i][j]);
        }
        puts("");
    }

    return TRUE;
}
/************************************************************************/
/************************************************************************/
/*
** GetStableMatchings(): fase finale dell'algoritmo che enumera tutte
** le soluzioni stabili visitando il grafo sparso delle rotazioni G_.
*/
void GetStableMatchings(void)
{
    size_t i;
    size_t rho;
    size_t n_r;
    char buff[24];

    if (SM.Q_bottom == SM.Q_top) {
        return;
    }

    rho = SM.Exp_rho[SM.Q_top++];
    n_r = (size_t)SM.Rho[rho][SM.size].m;

#ifdef VERBOSE
    printf("> rho%lu\n", (unsigned long)rho);
#endif
    /* Applica la rotazione per produrre la soluzione SM(i+1) */
    for (i = 0U; i < n_r; ++i) {
        SM.Solution[SM.Rho[rho][i].m] = SM.Rho[rho][(i + 1U) % n_r].w;
    }
    sprintf(buff, "SM%02lu: ", (unsigned long)SM.soln_cnt++);
    DisplaySolution(SM.Solution, buff);

    /* Scansione del "vicinato" della rotazione corrente */
    for (i = 0U; i < SM.TotalRho; ++i) {
        if (SM.AdjMatrix[rho][i] == TRUE) {
            SM.Indegree[i] -= 1U;
            if (0U == SM.Indegree[i]) {
                SM.Exp_rho[SM.Q_bottom++] = i;
            }
        }
    }

    /* Prima chiamata ricorsiva (sottoalbero con rho applicata) */
    GetStableMatchings();

    /* Backtracking su Indegree e coda FIFO */
    for (i = 0U; i < SM.TotalRho; ++i) {
        if (SM.AdjMatrix[rho][i] == TRUE) {
            SM.Indegree[i] += 1U;
            if (1U == SM.Indegree[i]) {
                SM.Q_bottom--;
            }
        }
    }

    /* Ripristina la rotazione per tornare a SM(i) */
    for (i = 0U; i < n_r; ++i) {
        SM.Solution[SM.Rho[rho][i].m] = SM.Rho[rho][i].w;
    }

    /* Seconda chiamata ricorsiva (sottoalbero senza rho) */
    GetStableMatchings();
    SM.Q_top--;
}
/************************************************************************/
/************************************************************************/
int main(void)
{
    boole_t res;
    size_t total_solns;

    /* Inizializzazione strutture dati */
    res = InitData();
    if (FALSE == res) {
        return EXIT_FAILURE;
    }

    puts(H_SEP_LINE "\n>> Algoritmo di Gusfield e Irving per l'enumerazione"
         "\n>> esaustiva delle soluzioni stabili di SM.\n" H_SEP_LINE);
    puts("***** Liste di preferenze date:");
    DisplayPrefs();

    /*
    ** STEP 1: Elaborazione GS-lists ridotte e soluzioni estremali SM0, SMz.
    */
    puts(H_SEP_LINE "\n>> STEP 1: Elaborazione GS-lists e soluzioni"
         " estremali SM0, SMz.\n" H_SEP_LINE);
    FindGSLists();
    if (0 == memcmp(SM.M_Optimal, SM.F_Optimal, SM.size * sizeof(marriage_t))) {
        puts("Il problema ammette un'unica soluzione stabile:");
        DisplaySolution(SM.M_Optimal, "SM00: ");
        FreeData();
#ifdef RET_COUNT
        return 1;
#else
        return EXIT_SUCCESS;
#endif
    }
    puts("***** Soluzioni estremali:");
    DisplaySolution(SM.M_Optimal, "SM0: ");
    DisplaySolution(SM.F_Optimal, "SMz: ");
    puts("\n***** Liste di preferenze ridotte:");
    DisplayPrefs();

    /*
    ** STEP 2: Elenco delle rotazioni rho.
    */
    puts(H_SEP_LINE "\n>> STEP 2: Elenco delle rotazioni rho.\n" H_SEP_LINE);
    memcpy(SM.Solution, SM.M_Optimal, SM.size * sizeof(marriage_t));
    FindRotations();
    printf("***** Rotazioni presenti....: %lu\n", (unsigned long)SM.TotalRho);
    DisplayRotations();
    /* DisplayStableCouples(); */

    /* Allocazioni dinamiche condizionate dal numero totale di nodi. */
    res = AllocData();
    if (FALSE == res) {
        FreeData();
        return EXIT_FAILURE;
    }

    /*
    ** STEP 3: Creazione del grafo sparso G_ con chiusura transitiva in
    ** PI(TSM).
    */
    puts(H_SEP_LINE "\n>> STEP 3: Creazione del grafo sparso G_.\n" H_SEP_LINE);
    res = BuildGraph();
    if (FALSE == res) {
        FreeData();
        return EXIT_FAILURE;
    }

    /*
    ** STEP 4: Visita del grafo G_ ed enumerazione esaustiva di TSM.
    */
    puts(H_SEP_LINE "\n>> STEP 4: Elenco delle soluzioni stabili.\n" H_SEP_LINE);
    memcpy(SM.Solution, SM.M_Optimal, SM.size * sizeof(marriage_t));
    DisplaySolution(SM.Solution, "SM00: ");

    GetStableMatchings();

    total_solns = SM.soln_cnt;
    printf(H_SEP_LINE "\n>> TOTALE: %lu soluzioni stabili "
           "trovate.\n" H_SEP_LINE "\n", (unsigned long)total_solns);

    FreeData();

#ifdef RET_COUNT
    return (int)total_solns;
#else
    return EXIT_SUCCESS;
#endif
}
/************************************************************************/
/* EOF: Stable_GI.c                                                     */
/************************************************************************/
