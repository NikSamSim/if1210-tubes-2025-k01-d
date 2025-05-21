#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createStack(Stack *s)
{
    IdxTop(*s) = IDX_UNDEFF;
}

boolean isStackEmpty(Stack *s)
{
    return IdxTop(*s) == IDX_UNDEFF;
}

boolean isStackFull(Stack *s)
{
    return IdxTop(*s) == MAX_STACK - 1;
}

void push(Stack *s, const char *val)
{
    if (!isStackFull(s))
    {
        IdxTop(*s)++;
        DataTop(*s) = strdup(val);
    }
}

char *pop(Stack *s)
{
    if (!isStackEmpty(s))
    {
        char *val = DataTop(*s);
        IdxTop(*s)--;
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
    return DataTop(*s);
}