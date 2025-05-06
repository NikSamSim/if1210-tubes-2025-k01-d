#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

boolean doesLocationExist(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file)
    {
        fclose(file);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void makeFolder(const char *path)
{
    char perintah[MAX_CAPACITY];
    snprintf(perintah, sizeof(perintah), "mkdir %s", path);
    system(perintah);
}