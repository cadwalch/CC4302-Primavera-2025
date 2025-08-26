#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "prod.h"

typedef struct {
    int *a;
    int i, j;
    int p;
    BigNum *result;
} Args;

void *thread_function(void *p) {
    Args *parg = (Args *)p;
    parg->result = parArrayProd(parg->a, parg->i, parg->j, parg->p);
    return NULL;
}

BigNum *parArrayProd(int a[], int i, int j, int p) {
    if (i == j) {
        return smallNum(a[i]);
    }
    if (p == 1) {
        return seqArrayProd(a, i, j);
    }

    int h = (i + j) / 2;

    pthread_t pid;
    Args arg = { a, i, h, p / 2, NULL };
    pthread_create(&pid, NULL, thread_function, &arg);

    BigNum *right = parArrayProd(a, h + 1, j, p - p / 2);

    pthread_join(pid, NULL);
    BigNum *left = arg.result;

    BigNum *prod = bigMul(left, right);
    freeBigNum(left);
    freeBigNum(right);
    return prod;
}
