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
    IDX_TOP(*s) = IDX_UNDEFF;
}

int lengthStack(Stack *s)
{
    return s->idx_top + 1;
}

boolean isStackEmpty(Stack *s)
{
    return IDX_TOP(*s) == IDX_UNDEFF;
}

boolean isStackFull(Stack *s)
{
    return IDX_TOP(*s) == MAX_STACK - 1;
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

void copyStack(Stack *in, Stack *out)
{
    out->idx_top = in->idx_top;
    for (int i = 0; i <= in->idx_top; i++)
    {
        out->data[i] = in->data[i];
    }
}

void freeStack(Stack *s)
{
    if (s == NULL)
        return;

    for (int i = 0; i <= s->idx_top; i++)
    {
        if (s->data[i] != NULL)
        {
            free(s->data[i]);
            s->data[i] = NULL;
        }
    }
    s->idx_top = IDX_UNDEFF;
}
