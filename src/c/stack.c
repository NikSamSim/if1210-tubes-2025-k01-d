#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createStack(Stack *s)
{
    s->idx_top = IDX_UNDEFF;
}

boolean isStackEmpty(Stack *s)
{
    return s->idx_top == IDX_UNDEFF;
}

boolean isStackFull(Stack *s)
{
    return s->idx_top == MAX_STACK - 1;
}

void push(Stack *s, const char *val)
{
    if (!isStackFull(s))
    {
        s->idx_top++;
        s->data[s->idx_top] = strdup(val);
    }
}

char *pop(Stack *s)
{
    if (!isStackEmpty(s))
    {
        char *val = s->data[s->idx_top];
        s->idx_top--;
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
    return s->data[s->idx_top];
}