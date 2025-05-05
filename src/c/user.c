#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

void createDatabaseUser(DatabasePengguna *db)
{
    db->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void addNewUser(DatabasePengguna *db, Pengguna pengguna_baru)
{
    if (db->jumlah >= db->kapasitas)
    {
        db->kapasitas *= 2;
        Pengguna *slot_baru = realloc(db->pengguna, sizeof(Pengguna) * db->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db->pengguna = slot_baru;
    }
    db->pengguna[db->jumlah++] = pengguna_baru;
}

int searchUser(DatabasePengguna *db, const char *username)
{
    for (int i = 0; i < db->jumlah; i++)
    {
        if (strcmp(db->pengguna[i].username, username) == 0)
        {
            return i;
        }
    }
    return -1;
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

int caseInsensitiveChecker(DatabasePengguna **db, const char *username)
{
    char copy_username[MAX_CAPACITY];
    strcpy(copy_username, username);
    toLower(copy_username);

    for (int i = 0; i < (*db)->jumlah; i++)
    {
        char copy_data_username[MAX_CAPACITY];
        strcpy(copy_data_username, (*db)->pengguna[i].username);
        toLower(copy_data_username);
        if (strcmp(copy_data_username, copy_username) == 0)
        {
            return i;
        }
    }
    return -1;
}

int doesFolderExist(const char *nama_folder)
{
    DIR *dir = opendir(nama_folder);
    if (dir)
    {
        closedir(dir);
        return 1;
    }
    return 0;
}

void freeDatabasePengguna(DatabasePengguna *db)
{
    free(db->pengguna);
    db->pengguna = NULL;
    db->jumlah = 0;
    db->kapasitas = 0;
}
