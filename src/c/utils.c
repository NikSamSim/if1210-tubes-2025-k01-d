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

void validasiAkses(Pengguna *current_user, boolean *status_login, const char *role)
{
    if (!status_login)
    {
        printf("Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, role) != 0)
    {
        printf("Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }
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