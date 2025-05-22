#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createList(List *l)
{
    l->data = (char **)malloc(MAX_LIST * sizeof(char *));
    l->nEff = 0;
    l->capacity = MAX_LIST;
}

boolean isIdxValid(List *l, int idx)
{
    return (idx >= 0 && idx < l->nEff);
}

void insertLast(List *l, const char *val)
{
    if (l->nEff == l->capacity)
    {
        l->capacity *= 2;
        l->data = (char **)realloc(l->data, l->capacity * sizeof(char *));
    }
    l->data[l->nEff++] = strdup(val);
}

void deleteAt(List *l, int idx)
{
    if (isIdxValid(l, idx))
    {
        free(l->data[idx]);
        l->data[idx] = NULL;
        for (int i = idx; i < l->nEff - 1; i++)
        {
            l->data[i] = l->data[i + 1];
        }
        l->data[l->nEff - 1] = NULL;
        l->nEff--;
    }
}

void freeList(List *l)
{
    for (int i = 0; i < l->nEff; i++)
    {
        free(l->data[i]);
    }
    free(l->data);
    l->data = 0;
    l->capacity = 0;
}
