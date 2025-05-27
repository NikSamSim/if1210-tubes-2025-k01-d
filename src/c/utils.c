#include <stdio.h>
#include <string.h>
#include "function.h"
#include "adt.h"

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int lastIdxUser(DatabasePengguna *db)
{
    if (isDatabaseUserEmpty(db))
    {
        return -1;
    }
    else
    {
        int max = db->pengguna[0].id;
        for (int i = 1; i < db->jumlah; i++)
        {
            if (max < db->pengguna[i].id)
            {
                max = db->pengguna[i].id;
            }
        }
        return max;
    }
}

void parseCSVField(char *dest, FILE *fp, char delimiter)
{
    int i = 0;
    char c;
    while ((c = fgetc(fp)) != delimiter && c != '\n' && c != EOF)
    {
        dest[i++] = c;
    }
    dest[i] = '\0';
}