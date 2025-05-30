#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"
#include "adt.h"
#include "functioh.h"

void assignDokter(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");

    char username[MAX_CAPACITY];
    char ruanganStr[10];

    printf("Username: ");
    scanf("%s", username);
    printf("Ruangan : ");
    scanf("%s", ruanganStr);

    printf("\n");

    int row = ruanganStr[0] - 'A';
    int col = atoi(&ruanganStr[1]) - 1;

    if (row < 0 || row >= d->baris || col < 0 || col >= d->kolom)
    {
        printf("Ruangan tidak valid!\n");
        return;
    }

    int indeks_dokter = searchDokterByUsername(db_dokter, username);
    if (indeks_dokter == IDX_UNDEFF)
    {
        printf("Tidak ada dokter dengan username %s!\n", username);
        return;
    }

    if (ruanganDokter(db_dokter, indeks_dokter) != -1)
    {
        printf("Dokter %s sudah menempati ruangan %s!\n", username, ruanganDokterStr(d, db_dokter, indeks_dokter));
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
            d->grid[row][col].dokter = &db_dokter->dokter[indeks_dokter];
            db_dokter->dokter[indeks_dokter].ruang = row * d->kolom + col;
            printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, ruanganStr);
        }
    }
}

void tambahDokter(DatabasePengguna *db_pengguna, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");
    char username[MAX_CAPACITY];
    char password[MAX_CAPACITY];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    int found = caseInsensitiveChecker(&db_pengguna, username);
    if (found != -1)
    {
        printf("Mohon maaf, Anda tidak dapat menambahkan Dokter dengan username %s karena username telah digunakan!\n", username);
    }
    else
    {
        Pengguna p;
        memset(&p, 0, sizeof(Pengguna));
        p.id = lastIdxUser(db_pengguna) + 1;
        strcpy(p.username, username);
        strcpy(p.password, password);
        strcpy(p.role, "dokter");
        addNewUser(db_pengguna, p);

        addNewDokter(db_dokter, p);
        printf("\nDokter %s berhasil ditambahkan!\n", username);
    }
}