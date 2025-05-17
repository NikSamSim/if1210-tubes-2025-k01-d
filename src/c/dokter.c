#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void createDatabaseDokter(DatabaseDokter *dd)
{
    dd->dokter = (Dokter *)malloc(sizeof(Dokter) * MAX_CAPACITY);
    dd->jumlah = 0;
    dd->kapasitas = MAX_CAPACITY;
}

void addNewDokter(DatabaseDokter *dd, Dokter dokter_baru)
{
    if (dd->jumlah >= dd->kapasitas)
    {
        dd->kapasitas *= 2;
        Dokter *slot_baru = realloc(dd->dokter, sizeof(Dokter) * dd->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        dd->dokter = slot_baru;
    }
    dd->dokter[dd->jumlah++] = dokter_baru;
}

int searchDokter(DatabaseDokter *dd, const char *username)
{
    for (int i = 0; i < dd->jumlah; i++)
    {
        if (strcmp(dd->dokter[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void freeDatabaseDokter(DatabaseDokter *dd)
{
    free(dd->dokter);
    dd->dokter = NULL;
    dd->jumlah = 0;
    dd->kapasitas = 0;
}

void tambahDokter(DatabasePengguna *db, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login)
{
    if (!(*status_login))
    {
        printf("Maaf, Anda belum login!\n");
    }
    else if (strcmp(current_user->role, "manager") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
    }
    else
    {
        char username[MAX_CAPACITY];
        char password[MAX_CAPACITY];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        int found = caseInsensitiveChecker(&db, username);
        if (found != -1)
        {
            printf("Mohon maaf, Anda tidak dapat menambahkan Dokter dengan username %s karena username telah digunakan!\n", username);
        }
        else
        {
            Pengguna p;
            memset(&p, 0, sizeof(Pengguna));
            p.id = db->jumlah + 1;
            strcpy(p.username, username);
            strcpy(p.password, password);
            strcpy(p.role, "dokter");
            addNewUser(db, p);

            Dokter dok;
            dok.data = malloc(sizeof(Pengguna));
            *(dok.data) = p;
            addNewDokter(dd, dok);
            printf("Dokter %s berhasil ditambahkan!\n", username);
        }
    }
}