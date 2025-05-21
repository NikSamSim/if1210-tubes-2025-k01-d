#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

#define IDX_TOP(s) (s).idx_top
#define DATA_TOP(s) (s).data[(s).idx_top]

void createStack(Stack *s)
{
<<<<<<< HEAD
    IdxTop(*s) = IDX_UNDEFF;
    == == == =
                 IDX_TOP(*s) = IDX_UNDEFF;
>>>>>>> origin/feat/map
}

boolean isStackEmpty(Stack *s)
{
<<<<<<< HEAD
    return IdxTop(*s) == IDX_UNDEFF;
    == == == =
                 return IDX_TOP(*s) == IDX_UNDEFF;
>>>>>>> origin/feat/map
}

boolean isStackFull(Stack *s)
{
<<<<<<< HEAD
    return IdxTop(*s) == MAX_STACK - 1;
    == == == =
                 return IDX_TOP(*s) == MAX_STACK - 1;
>>>>>>> origin/feat/map
}

void push(Stack *s, const char *val)
{
    if (!isStackFull(s))
    {
        IDX_TOP(*s)
        ++;
        DATA_TOP(*s) = strdup(val);
    }
}

char *pop(Stack *s)
{
    if (!isStackEmpty(s))
    {
        char *val = DATA_TOP(*s);
        IDX_TOP(*s)
        --;
        return val;
    }
    return NULL;
}

char *peek(Stack *s)
{
    if (isStackEmpty(s))
    {
        return NULL;
    }
    return DATA_TOP(*s);
}