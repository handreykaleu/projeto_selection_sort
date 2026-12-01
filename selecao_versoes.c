#include "selecao_versoes.h"

long long cnt = 0;

/* ------------------------------------------------------------------ */
/* v0 - codigo classico                                                */
/* f0(n) = 8n^2 + 12n + 2                                              */
/* ------------------------------------------------------------------ */
void v0(int v[], int n) {
    for (int i = (C(1), 0); (C(1), i < n); (C(1), i++)) {
        int menor = i;                                   C(1);
        for (int j = (C(1), 0); (C(1), j < n); (C(1), j++)) {
            C(5 + 1);   /* cond.: j>i, &&, v[j], v[menor], <  (5) + corpo (1) */
            if (j > i && v[j] < v[menor]) {
                menor = j;
            }
        }
        C(7);           /* aux=v[i] (2) + v[i]=v[menor] (3) + v[menor]=aux (2) */
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}

/* ------------------------------------------------------------------ */
/* v1 - o laco interno ja comeca em i+1 (o teste j>i fica, redundante) */
/* f1(n) = 4n^2 + 9n + 2                                               */
/* ------------------------------------------------------------------ */
void v1(int v[], int n) {
    for (int i = (C(1), 0); (C(1), i < n); (C(1), i++)) {
        int menor = i;                                   C(1);
        for (int j = (C(2), i + 1); (C(1), j < n); (C(1), j++)) {
            C(5 + 1);
            if (j > i && v[j] < v[menor]) {
                menor = j;
            }
        }
        C(7);
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}

/* ------------------------------------------------------------------ */
/* v2 - remove o teste redundante (j > i sempre vale agora)            */
/* f2(n) = 3n^2 + 10n + 2                                              */
/* ------------------------------------------------------------------ */
void v2(int v[], int n) {
    for (int i = (C(1), 0); (C(1), i < n); (C(1), i++)) {
        int menor = i;                                   C(1);
        for (int j = (C(2), i + 1); (C(1), j < n); (C(1), j++)) {
            C(3 + 1);   /* cond.: v[j], v[menor], <  (3) + corpo (1) */
            if (v[j] < v[menor]) {
                menor = j;
            }
        }
        C(7);
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}

/* ------------------------------------------------------------------ */
/* v3 - a ultima passada (i = n-1) nao faz nada util: para em n-2.     */
/*      n-1 e calculado UMA vez fora do laco.                          */
/* f3(n) = 3n^2 + 10n - 9                                              */
/* ------------------------------------------------------------------ */
void v3(int v[], int n) {
    int limite = n - 1;                                  C(2);
    for (int i = (C(1), 0); (C(1), i < limite); (C(1), i++)) {
        int menor = i;                                   C(1);
        for (int j = (C(2), i + 1); (C(1), j < n); (C(1), j++)) {
            C(3 + 1);
            if (v[j] < v[menor]) {
                menor = j;
            }
        }
        C(7);
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}

/* ------------------------------------------------------------------ */
/* v4 - laco interno desenrolado x2 (um teste de laco a cada 2 elem.)  */
/* f4(n) = (11n^2 + 42n - 40)/4        (n par)                         */
/* ------------------------------------------------------------------ */
void v4(int v[], int n) {
    int limite = n - 1;                                  C(2);
    for (int i = (C(1), 0); (C(1), i < limite); (C(1), i++)) {
        int menor = i;                                   C(1);
        int j = i + 1;                                   C(2);
        while ((C(1), j < limite)) {        /* j e j+1 existem */
            C(5); if (v[j] < v[menor]) menor = j;  j++;  /* 3 + 1 + j++ */
            C(5); if (v[j] < v[menor]) menor = j;  j++;
        }
        C(1);
        if (j < n) {                        /* sobrou 1 elemento */
            C(4);
            if (v[j] < v[menor]) menor = j;
        }
        C(7);
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}

/* ------------------------------------------------------------------ */
/* v5 - desenrolado x4 + laco simples para o resto (0 a 3 elementos)   */
/* f5(n) = (21n^2 + 100n - 64)/8       (n multiplo de 4)               */
/* ------------------------------------------------------------------ */
void v5(int v[], int n) {
    int limite = n - 1;                                  C(2);
    int lim4   = n - 3;                                  C(2);
    for (int i = (C(1), 0); (C(1), i < limite); (C(1), i++)) {
        int menor = i;                                   C(1);
        int j = i + 1;                                   C(2);
        while ((C(1), j < lim4)) {          /* j..j+3 existem */
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
        }
        while ((C(1), j < n)) {             /* resto */
            C(5); if (v[j] < v[menor]) menor = j;  j++;
        }
        C(7);
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}

/* ------------------------------------------------------------------ */
/* v6 - desenrolado x8 + laco simples para o resto (0 a 7 elementos)   */
/* f6(n) = (41n^2 + 232n - 128)/16     (n multiplo de 8)               */
/* ------------------------------------------------------------------ */
void v6(int v[], int n) {
    int limite = n - 1;                                  C(2);
    int lim8   = n - 7;                                  C(2);
    for (int i = (C(1), 0); (C(1), i < limite); (C(1), i++)) {
        int menor = i;                                   C(1);
        int j = i + 1;                                   C(2);
        while ((C(1), j < lim8)) {          /* j..j+7 existem */
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
            C(5); if (v[j] < v[menor]) menor = j;  j++;
        }
        while ((C(1), j < n)) {             /* resto */
            C(5); if (v[j] < v[menor]) menor = j;  j++;
        }
        C(7);
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}

/* ------------------------------------------------------------------ */
/* vx1 (experimental) - v3 + valor do menor em variavel local          */
/*     + troca sem aux.  Pior caso: PIORA (+1 por volta interna).      */
/* fx1(n) = (7n^2 + 19n - 18)/2                                        */
/* ------------------------------------------------------------------ */
void vx1(int v[], int n) {
    int limite = n - 1;                                  C(2);
    for (int i = (C(1), 0); (C(1), i < limite); (C(1), i++)) {
        int menor  = i;                                  C(1);
        int vmenor = v[i];                               C(2);
        for (int j = (C(2), i + 1); (C(1), j < n); (C(1), j++)) {
            C(2 + 3);   /* cond.: v[j], <  (2) + corpo: menor=j (1), vmenor=v[j] (2) */
            if (v[j] < vmenor) {
                menor = j;
                vmenor = v[j];
            }
        }
        C(5);           /* v[menor]=v[i] (3) + v[i]=vmenor (2) */
        v[menor] = v[i];
        v[i] = vmenor;
    }
}

/* ------------------------------------------------------------------ */
/* vx2 (experimental) - vx1 + so troca se menor != i                   */
/*     Pior caso: PIORA mais (+1 por volta externa).                   */
/* fx2(n) = (7n^2 + 21n - 20)/2                                        */
/* ------------------------------------------------------------------ */
void vx2(int v[], int n) {
    int limite = n - 1;                                  C(2);
    for (int i = (C(1), 0); (C(1), i < limite); (C(1), i++)) {
        int menor  = i;                                  C(1);
        int vmenor = v[i];                               C(2);
        for (int j = (C(2), i + 1); (C(1), j < n); (C(1), j++)) {
            C(2 + 3);
            if (v[j] < vmenor) {
                menor = j;
                vmenor = v[j];
            }
        }
        C(1 + 5);       /* menor != i (1) + troca (5), pior caso: troca sempre */
        if (menor != i) {
            v[menor] = v[i];
            v[i] = vmenor;
        }
    }
}

sort_fn VERSOES[NVERSOES] = { v0, v1, v2, v3, v4, v5, v6, vx1, vx2 };
const char *NOMES[NVERSOES] = { "v0", "v1", "v2", "v3", "v4", "v5", "v6", "vx1", "vx2" };
