/* File : utils.h */
/* Berisi fungsi-fungsi helper umum seperti validasi, parsing CSV, case insensitive checking, dan utilities lain */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
<<<<<<< HEAD:src/utils/helper_general.c
=======
#include "function.h"
>>>>>>> origin/main:src/c/utils.c
#include "boolean.h"
#include "adt.h"
#include "functioh.h"

/* Membersihkan input buffer dari karakter '\n' atau EOF */
/* I.S. buffer input mungkin mengandung karakter '\n' atau sisa input */
/* F.S. buffer input dibersihkan hingga mencapai newline atau EOF */
/* Proses: Membaca dan membuang karakter hingga '\n' atau EOF */
void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Validasi akses berdasarkan role pengguna */
/* I.S. current_user sudah terdefinisi, status_login dan role diberikan */
/* F.S. Jika belum login atau role tidak cocok, menampilkan pesan dan mengembalikan kontrol */
/* Proses: Membandingkan status login dan role dengan yang diharapkan */
int validasiAkses(Pengguna *current_user, boolean *status_login, const char *role)
{
    if (!status_login)
    {
        printf("Anda belum login!\n");
        return FALSE;
    }

    if (strcmp(current_user->role, role) != 0)
    {
        printf("Anda tidak memiliki akses ke fitur ini!\n");
<<<<<<< HEAD:src/utils/helper_general.c
        return;
    }
}

=======
        return FALSE;
    }

    return TRUE;
}

/* Parsing field CSV dari file dengan delimiter tertentu */
/* I.S. fp pada posisi awal field, delimiter dan dest terdefinisi */
/* F.S. dest berisi string hasil baca hingga delimiter, newline, atau EOF */
/* Proses: Membaca karakter hingga delimiter atau newline */
>>>>>>> origin/main:src/c/utils.c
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

/* Mengubah seluruh karakter string ke lowercase */
/* I.S. s adalah string dengan campuran huruf besar dan kecil */
/* F.S. s berisi string dengan semua huruf kecil */
/* Proses: Melakukan iterasi karakter dan mengubah huruf kapital menjadi kecil */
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

/* Mencari index pengguna berdasarkan username (case insensitive) */
/* I.S. db_pengguna terdefinisi dan username diberikan */
/* F.S. Mengembalikan indeks pengguna jika ditemukan, -1 jika tidak */
/* Proses: Membandingkan username dalam database dengan username input tanpa case sensitivity */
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
<<<<<<< HEAD:src/utils/helper_general.c
    return -1;
}

int bandingkanNama(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (*a >= '0' && *a <= '9' && *b >= '0' && *b <= '9')
        {
            int num1 = 0;
            int num2 = 0;

            while (*a >= '0' && *a <= '9')
            {
                num1 = num1 * 10 + (*a - '0');
                a++;
            }

            while (*b >= '0' && *b <= '9')
            {
                num2 = num2 * 10 + (*b - '0');
                b++;
            }

            if (num1 != num2)
            {
                return num1 - num2;
            }
        }
        else
        {
            if (*a != *b)
            {
                if (*a > *b)
                {
                    return 1;
                }
                else
                {
                    return -1;
                }
            }

            a++;
            b++;
        }
    }

    return *a - *b;
}

void deskripsiSort(int mode, int order, const char *tipe)
{
    printf("\nMenampilkan %s dengan ", tipe);

    if (mode == 1)
    {
        printf("ID terurut ");
    }
    else
    {
        printf("nama terurut ");
    }

    if (order == 1)
    {
        printf("ascending...\n");
    }
    else
    {
        printf("descending...\n");
    }
}
=======
    return IDX_UNDEFF;
}
>>>>>>> origin/main:src/c/utils.c
