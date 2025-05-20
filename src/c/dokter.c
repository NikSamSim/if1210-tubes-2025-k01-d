#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createDatabaseDokter(DatabaseDokter *dd)
{
    dd->dokter = (Dokter *)malloc(sizeof(Dokter) * MAX_CAPACITY);
    dd->jumlah = 0;
    dd->kapasitas = MAX_CAPACITY;
}

void addNewDokter(DatabaseDokter *dd, Dokter dokter_baru)
{
    dokter_baru.ruang = -1;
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
            printf("\nDokter %s berhasil ditambahkan!\n", username);
        }
    }
}

int ruanganDokter(DatabaseDokter *dd, int i)
{
    return dd->dokter[i].ruang;
}

char *ruanganDokterStr(Denah *d, DatabaseDokter *dd, int i)
{
    static char ruanganStr[10];
    int ruang = ruanganDokter(dd, i);
    if (ruang == -1)
    {
        strcpy(ruanganStr, "-");
    }
    else
    {
        int row = ruang / d->kolom;
        int col = ruang % d->kolom;
        sprintf(ruanganStr, "%c%d", 'A' + row, col + 1);
    }
    return ruanganStr;
}

char *dokterDiRuangan(Denah *d, int row, int col)
{
    return d->grid[row][col].dokter->username;
}

boolean isRuanganKosong(Denah *d, int row, int col)
{
    return (d->grid[row][col].dokter == NULL);
}

boolean isRuanganDitempatiDokterLain(Denah *d, int row, int col, const char *username)
{
    if (d->grid[row][col].dokter == NULL)
    {
        return FALSE;
    }
    return (strcmp(d->grid[row][col].dokter->username, username) != 0);
}

void assignDokter(Denah *d, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login)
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
        char ruanganStr[10];
        while (getchar() != '\n')
            ;
        printf("Username: ");
        scanf("%s", username);
        printf("Ruangan: ");
        scanf("%s", ruanganStr);

        printf("\n");

        int row = ruanganStr[0] - 'A';
        int col = atoi(&ruanganStr[1]) - 1;

        if (row < 0 || row >= d->baris || col < 0 || col >= d->kolom)
        {
            printf("Ruangan tidak valid!\n");
            return;
        }

        int found = searchDokter(dd, username);
        if (found == -1)
        {
            printf("Tidak ada dokter dengan username %s!\n", username);
        }
        else
        {
            if (ruanganDokter(dd, found) != -1)
            {
                printf("Dokter %s sudah menempati ruangan %s!\n", username, ruanganDokterStr(d, dd, found));
                if (isRuanganDitempatiDokterLain(d, row, col, username))
                {
                    printf("Ruangan %s juga sudah ditempati dokter %s!\n", ruanganStr, dokterDiRuangan(d, row, col));
                }
            }
            else
            {
                if (!isRuanganKosong(d, row, col))
                {
                    printf("Dokter %s sudah menempati ruangan %s!\n", dokterDiRuangan(d, row, col), ruanganStr);
                    printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
                }
                else
                {
                    d->grid[row][col].dokter = dd->dokter[found].data;
                    dd->dokter[found].ruang = row * d->kolom + col;
                    printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, ruanganStr);
                }
            }
        }
    }
}

void printDokter(DatabaseDokter *dd)
{
    printf("+----------------------+----------+\n");
    printf("| %-20s | %-8s |\n", "Username", "Ruangan");
    printf("+----------------------+----------+\n");

    for (int i = 0; i < dd->jumlah; i++)
    {
        int ruang = dd->dokter[i].ruang;
        if (ruang == -1)
        {
            printf("| %-20s | %-8s |\n", dd->dokter[i].data->username, "-");
        }
        else
        {
            printf("| %-20s | %-8d |\n", dd->dokter[i].data->username, ruang);
        }
    }

    printf("+----------------------+----------+\n");
}
