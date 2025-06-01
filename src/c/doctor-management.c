/* File : doctor_management.c */
/* Berisi fungsi manajemen dokter seperti menambah dan menugaskan dokter ke ruangan */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

/* *** Menambahkan Dokter Baru *** */

/* I.S. :
   - current_user adalah pengguna dengan role "manager" yang sudah login (status_login = true)
   - Database pengguna dan dokter telah terdefinisi
*/
/* F.S. :
   - Jika username belum digunakan, pengguna baru dengan role "dokter" ditambahkan ke database
   - Jika username sudah ada, muncul pesan kesalahan dan tidak dilakukan perubahan
*/
/* Proses : Menambahkan dokter baru ke database pengguna dan database dokter */
void tambahDokter(DatabasePengguna *db_pengguna, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    char username[MAX_CAPACITY];
    char password[MAX_CAPACITY];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    int found = caseInsensitiveChecker(&db_pengguna, username);
    if (found != IDX_UNDEFF)
    {
        printf("Mohon maaf, Anda tidak dapat menambahkan Dokter dengan username %s karena username telah digunakan!\n", username);
        clearInputBuffer();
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

        int idx_new_doctor = db_pengguna->jumlah - 1;
        addNewDokter(db_dokter, &db_pengguna->pengguna[idx_new_doctor], 0);
        printf("\nDokter %s berhasil ditambahkan!\n", username);
        clearInputBuffer();
    }
}

/* ********** Selektor  ********** */

/* Mengembalikan pointer ke username dokter yang ada di ruangan (row, col) */
/* I.S. Denah d terdefinisi, posisi (row, col) valid dan terdapat dokter di ruangan */
/* F.S. Mengembalikan pointer ke string username dokter di ruangan tersebut */
char *dokterDiRuangan(Denah *d, int row, int col)
{
    return d->grid[row][col].dokter->data->username;
}

/* ********** Predikat ********** */

/* Mengembalikan TRUE jika ruangan pada posisi (row, col) kosong (tidak ada dokter) */
/* I.S. Denah d terdefinisi, posisi (row, col) valid dalam grid */
/* F.S. Mengembalikan TRUE jika ruangan kosong, FALSE jika ada dokter */
boolean isRuanganKosong(Denah *d, int row, int col)
{
    return (d->grid[row][col].dokter == NULL);
}

/* Mengembalikan TRUE jika ruangan (row, col) ditempati dokter dengan username berbeda dari parameter username */
/* I.S. Denah d terdefinisi, posisi (row, col) valid */
/* F.S. TRUE jika ada dokter di ruangan dan username dokter berbeda dengan parameter; FALSE jika kosong atau sama */
boolean isRuanganDitempatiDokterLain(Denah *d, int row, int col, const char *username)
{
    if (d->grid[row][col].dokter == NULL)
    {
        return FALSE;
    }
    return (strcmp(d->grid[row][col].dokter->data->username, username) != 0);
}

/* *** Menugaskan Dokter ke Ruangan *** */

/* I.S. :
   - current_user adalah pengguna dengan role "manager" yang sudah login (status_login = true)
   - Denah dan database dokter telah terdefinisi
   - Ruangan input diberikan dalam format string (misal: A3)
*/
/* F.S. :
   - Jika valid: dokter ditugaskan ke ruangan tersebut
   - Jika tidak valid atau ruangan sudah ditempati: muncul pesan kesalahan, tidak ada perubahan yang dilakukan
*/
/* Proses : Menugaskan dokter ke ruangan tertentu dalam denah rumah sakit */
void assignDokter(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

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

    if (ruanganDokter(db_dokter, indeks_dokter) != IDX_UNDEFF)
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