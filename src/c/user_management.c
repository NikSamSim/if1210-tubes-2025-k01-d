#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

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

void loginPengguna(DatabasePengguna *db, boolean *status_login, Pengguna *current_user)
{
    if (*status_login == FALSE)
    {
        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);
        printf("\n");

        int found = searchUser(db, username);
        if (found == -1)
        {
            printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s\n", username);
        }
        else
        {
            if (strcmp(db->pengguna[found].password, password) == 0)
            {
                *(current_user) = db->pengguna[found];
                *status_login = TRUE;
                if (strcmp(db->pengguna[found].role, "manager") == 0)
                {
                    printf("Selamat datang Manager %s!\n", username);
                }
                else if (strcmp(db->pengguna[found].role, "dokter") == 0)
                {
                    printf("Selamat datang Dokter %s!\n", username);
                }
                else
                {
                    printf("Selamat datang, %s! Ada keluhan apa?\n", username);
                }
            }
            else
            {
                printf("Password salah untuk pengguna bernama %s!\n", username);
            }
        }
    }
    else
    {
        printf("Anda sudah login, silakan logout terlebih dahulu!\n");
    }
}

void registerPasien(DatabasePengguna *db, DatabasePasien *dp, boolean *status_login)
{
    if (*status_login == FALSE)
    {
        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);
        printf("\n");

        int found = caseInsensitiveChecker(&db, username);
        if (found != -1)
        {
            printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username);
        }
        else
        {
            Pengguna pengguna_baru;
            pengguna_baru.id = lastIdxUser(db) + 1;
            strcpy(pengguna_baru.username, username);
            strcpy(pengguna_baru.password, password);
            strcpy(pengguna_baru.role, "pasien");

            addNewUser(db, pengguna_baru);

            Pengguna *pengguna_ptr = &db->pengguna[db->jumlah - 1];
            Pasien pasien_baru;
            pasien_baru.data = pengguna_ptr;
            createStack(&pasien_baru.perut);
            createListObat(&pasien_baru.inventory);
            strcpy(pasien_baru.riwayat_penyakit, "");

            addNewPasien(dp, pasien_baru);
        }
    }
    else
    {
        printf("Anda sudah Login! Silahkan logout terlebih dahulu untuk registrasi\n");
    }
}

void logout(boolean *status_login, Pengguna *current_user)
{
    if (*status_login == TRUE)
    {
        current_user->id = 0;
        strcpy(current_user->password, "");
        strcpy(current_user->role, "");
        strcpy(current_user->username, "");
        *status_login = FALSE;
        printf("Sampai jumpa!\n");
    }
    else
    {
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu!\n");
    }
}

void keluarProgram(Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabasePenyakit *dpy, DatabaseObat *dob, MapObatPenyakit *dbOP, Manager *manager, boolean *status)
{
    char simpanFile;
    while (TRUE)
    {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf(" %c", &simpanFile);
        if (simpanFile == 'y' || simpanFile == 'n')
            break;
    }
    if (simpanFile == 'y')
    {
        saveFiles(d, db, dp, dd, dpy, dob, dbOP, manager);
        *status = FALSE;
    }
    else
    {
        *status = FALSE;
    }
}

void lupaPassword(DatabasePengguna *db, boolean *status_pengguna)
{
    if (*status_pengguna == TRUE)
    {
        char username[100], kode_unik[200];
        printf("Username: ");
        scanf("%s", username);
        printf("Kode Unik: ");
        scanf("%s", kode_unik);

        int index_pengguna = -1;
        for (int i = 0; i < db->kapasitas; i++)
        {
            if (strcmp(db->pengguna[i].username, username) == 0)
            {
                index_pengguna = i;
                break;
            }
        }

        if (index_pengguna == -1)
        {
            printf("Username tidak terdaftar!\n");
            return;
        }

        // Buat RLE
        int len = strlen(username);
        char *rle_result = (char *)malloc(2 * len + 1); // max RLE size
        if (!rle_result)
        {
            fprintf(stderr, "Memory allocation failed.\n");
            return;
        }

        int count, pos = 0;
        for (int i = 0; i < len; i++)
        {
            count = 1;
            while (i < len - 1 && username[i] == username[i + 1])
            {
                count++;
                i++;
            }
            if (count == 1)
                pos += sprintf(rle_result + pos, "%c", username[i]);
            else
                pos += sprintf(rle_result + pos, "%d%c", count, username[i]);
        }
        rle_result[pos] = '\0';

        if (strcmp(rle_result, kode_unik) == 0)
        {
            printf("Halo %s %s, silahkan daftarkan ulang password anda!\n",
                   db->pengguna[index_pengguna].role,
                   db->pengguna[index_pengguna].username);
            printf("Password Baru: ");
            scanf("%s", db->pengguna[index_pengguna].password);
        }
        else
        {
            printf("Kode unik salah!\n");
        }

        free(rle_result);
    }
    else
    {
        printf("Anda belum Login! silahkan login terlebih dahulu untuk mengganti Password\n");
    }
}

void printDataPengguna(DatabasePengguna *db, DatabasePasien *dp)
{
    printf("id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;kadar_kolesterol_ldl;trombosit\n");

    for (int i = 0; i < db->jumlah; i++)
    {
        Pengguna user = db->pengguna[i];

        if (strcmp(user.role, "pasien") == 0)
        {
            Pasien *p = NULL;
            for (int j = 0; j < dp->jumlah; j++)
            {
                if (dp->pasien[j].data->id == user.id)
                {
                    p = &dp->pasien[j];
                    break;
                }
            }

            if (p != NULL)
            {
                printf("%d;%s;%s;%s;%s;%f;%d;%d;%d;%f;%d;%f;%d;%d;%d\n",
                       user.id, user.username, user.password, user.role,
                       p->riwayat_penyakit,
                       p->suhu_tubuh,
                       p->tekanan_darah_sistolik,
                       p->tekanan_darah_diastolik,
                       p->detak_jantung,
                       p->saturasi_oksigen,
                       p->kadar_gula_darah,
                       p->berat_badan,
                       p->tinggi_badan,
                       p->kadar_kolesterol,
                       p->trombosit);
            }
        }
        else
        {
            printf("%d;%s;%s;%s;;;;;;;;;;;;\n", user.id, user.username, user.password, user.role);
        }
    }
}
