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

int lastIdxUser(DatabasePengguna *db_pengguna)
{
    if (isDatabaseUserEmpty(db_pengguna))
    {
        return IDX_UNDEFF;
    }
    else
    {
        int max = db_pengguna->pengguna[0].id;
        for (int i = 1; i < db_pengguna->jumlah; i++)
        {
            if (max < db_pengguna->pengguna[i].id)
            {
                max = db_pengguna->pengguna[i].id;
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

void toLower(char *s)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
        {
            s[i] = s[i] + ('a' - 'A');
        }
    }
}

int caseInsensitiveChecker(DatabasePengguna **db_pengguna, const char *username)
{
    char copy_username[MAX_CAPACITY];
    strcpy(copy_username, username);
    toLower(copy_username);

    for (int i = 0; i < (*db_pengguna)->jumlah; i++)
    {
        char copy_data_username[MAX_CAPACITY];
        strcpy(copy_data_username, (*db_pengguna)->pengguna[i].username);
        toLower(copy_data_username);
        if (strcmp(copy_data_username, copy_username) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}