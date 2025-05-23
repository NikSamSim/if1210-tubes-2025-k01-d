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
