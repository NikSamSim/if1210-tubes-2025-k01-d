/* File : adt_User.h */
/* ADT Pengguna dan DatabasePengguna */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* ************ Konstruktor ************ */

/* I.S. sembarang */
/* F.S. Terbentuk database pengguna kosong dengan kapasitas awal MAX_CAPACITY */
void createDatabaseUser(DatabasePengguna *db_pengguna)
{
    db_pengguna->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * MAX_CAPACITY);
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = MAX_CAPACITY;
}

/* ************ Predikat ************ */

/* Mengirim true jika database pengguna kosong */
boolean isDatabaseUserEmpty(DatabasePengguna *db_pengguna)
{
    return db_pengguna->jumlah == 0;
}

/* ************ Operasi Add/Delete ************ */

/* Menambahkan pengguna_baru ke database */
/* I.S. database pengguna terdefinisi */
/* F.S. pengguna_baru ditambahkan ke dalam database. Jika kapasitas penuh, diperbesar secara dinamis */
void addNewUser(DatabasePengguna *db_pengguna, Pengguna pengguna_baru)
{
    if (db_pengguna->jumlah >= db_pengguna->kapasitas)
    {
        db_pengguna->kapasitas *= 2;
        Pengguna *slot_baru = realloc(db_pengguna->pengguna, sizeof(Pengguna) * db_pengguna->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db_pengguna->pengguna = slot_baru;
    }
    db_pengguna->pengguna[db_pengguna->jumlah++] = pengguna_baru;
}

/* Menghapus pengguna pada indeks ke-idx dari database */
/* I.S. idx adalah indeks yang valid dalam database */
/* F.S. pengguna pada indeks idx dihapus dan elemen setelahnya digeser ke kiri */
void deleteUser(DatabasePengguna *db_pengguna, int idx)
{
    for (int i = idx; i < db_pengguna->jumlah; i++)
    {
        db_pengguna->pengguna[i] = db_pengguna->pengguna[i + 1];
    }
    db_pengguna->jumlah--;
}

/* *** Getter *** */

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

/* *** Operasi Searching *** */

/* Mengirim indeks pengguna dengan username yang sesuai, atau -1 jika tidak ditemukan */
int searchUser(DatabasePengguna *db_pengguna, const char *username)
{
    for (int i = 0; i < db_pengguna->jumlah; i++)
    {
        if (strcmp(db_pengguna->pengguna[i].username, username) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* *** Destruktor *** */

/* Membebaskan memori dinamis yang digunakan oleh database pengguna */
/* I.S. database pengguna terdefinisi */
/* F.S. memori dinamis dibebaskan dan pointer diset ke NULL */
void freeDatabasePengguna(DatabasePengguna *db_pengguna)
{
    free(db_pengguna->pengguna);
    db_pengguna->pengguna = NULL;
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = 0;
}

/* *** Pemrosesan file user.csv *** */

/* Membaca data pengguna (admin, pasien, dokter) dari folder `nama_folder_buka` */
/* I.S. Database pengguna, pasien, dokter, dan manager mungkin kosong */
/* F.S. File pengguna dibaca dan diisi ke masing-masing database */
void loadUser(char *nama_folder_buka, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Manager *manager)
{
    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_buka);
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        printf("File user.csv tidak ditemukan.\n");
        return;
    }

    char buffer[1024];
    fgets(buffer, sizeof(buffer), file); // skip header

    while (fgets(buffer, sizeof(buffer), file))
    {
        Pengguna p;
        memset(&p, 0, sizeof(Pengguna));

        int substring = 1, j = 0;
        char temp[MAX_CAPACITY];
        Pasien pas;
        int is_pasien = 0;
        int temp_aura;

        for (int k = 0;; k++)
        {
            char c = buffer[k];
            if (c == ';' || c == '\n' || c == '\0') // <-- PEMISAH DIPERBARUI
            {
                temp[j] = '\0';

                if (substring == 1)
                    p.id = atoi(temp);
                else if (substring == 2)
                    strcpy(p.username, temp);
                else if (substring == 3)
                    strcpy(p.password, temp);
                else if (substring == 4)
                    strcpy(p.role, temp);
                else if (substring == 16)
                {
                    temp_aura = atoi(temp);
                    printf("%d\n", temp_aura);
                }
                else
                {
                    if (strcmp(p.role, "pasien") == 0)
                    {
                        if (!is_pasien)
                        {
                            memset(&pas, 0, sizeof(Pasien));
                            pas.data = malloc(sizeof(Pengguna));
                            *(pas.data) = p;
                            is_pasien = 1;

                            createListObat(&pas.inventory);
                            createStack(&pas.perut);
                            pas.nyawa = 3;
                        }
                        if (substring == 5)
                            strcpy(pas.riwayat_penyakit, temp);
                        else if (substring == 6)
                            pas.suhu_tubuh = atof(temp);
                        else if (substring == 7)
                            pas.tekanan_darah_sistolik = atoi(temp);
                        else if (substring == 8)
                            pas.tekanan_darah_diastolik = atoi(temp);
                        else if (substring == 9)
                            pas.detak_jantung = atoi(temp);
                        else if (substring == 10)
                            pas.saturasi_oksigen = atof(temp);
                        else if (substring == 11)
                            pas.kadar_gula_darah = atoi(temp);
                        else if (substring == 12)
                            pas.berat_badan = atof(temp);
                        else if (substring == 13)
                            pas.tinggi_badan = atoi(temp);
                        else if (substring == 14)
                            pas.kadar_kolesterol = atoi(temp);
                        else if (substring == 15)
                        {
                            pas.trombosit = atoi(temp);
                        }
                    }
                }

                substring++;
                j = 0;

                if (c == '\0' || c == '\n')
                    break;
            }
            else
            {
                temp[j++] = c;
            }
        }

        if (substring != 16)
        {
            printf("Peringatan: baris dengan ID %d hanya memiliki %d kolom\n", p.id, substring);
        }

        addNewUser(db_pengguna, p);

        if (strcmp(p.role, "pasien") == 0)
        {
            addNewPasien(db_pasien, pas);
        }
        else if (strcmp(p.role, "dokter") == 0)
        {
            addNewDokter(db_dokter, p, temp_aura);
        }
        else if (strcmp(p.role, "manager") == 0)
        {
            manager->data = p;
        }
    }

    fclose(file);
}

/* Menyimpan data pengguna (admin, pasien, dokter) ke folder `nama_folder_tutup` */
/* I.S. Database pengguna dan pasien telah terisi */
/* F.S. File pengguna ditulis di folder tujuan penyimpanan */
void saveUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, const char *nama_folder_tutup)
{
    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_tutup);
    FILE *file = fopen(path, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file user.csv.\n");
        return;
    }

    fprintf(file, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;trombosit;aura_dokter\n");

    int idx_pasien = 0;
    for (int i = 0; i < db_pengguna->jumlah; i++)
    {

        fprintf(file, "%d;%s;%s;%s", db_pengguna->pengguna[i].id, db_pengguna->pengguna[i].username, db_pengguna->pengguna[i].password, db_pengguna->pengguna[i].role);

        if (strcmp(db_pengguna->pengguna[i].role, "pasien") == 0)
        {
            if (idx_pasien != IDX_UNDEFF)
            {
                Pasien pasien = db_pasien->pasien[idx_pasien];
                fprintf(file, ";%s;%f;%d;%d;%d;%f;%d;%f;%d;%d;%d;\n",
                        pasien.riwayat_penyakit,
                        pasien.suhu_tubuh,
                        pasien.tekanan_darah_sistolik,
                        pasien.tekanan_darah_diastolik,
                        pasien.detak_jantung,
                        pasien.saturasi_oksigen,
                        pasien.kadar_gula_darah,
                        pasien.berat_badan,
                        pasien.tinggi_badan,
                        pasien.kadar_kolesterol,
                        pasien.trombosit);
            }
            idx_pasien++;
        }
        else if (strcmp(db_pengguna->pengguna[i].role, "dokter") == 0)
        {
            int idx_dokter = searchDokterById(db_dokter, db_pengguna->pengguna[i].id);
            if (idx_dokter != IDX_UNDEFF)
            {
                fprintf(file, ";;;;;;;;;;;;%d\n", db_dokter->dokter[idx_dokter].aura);
            }
        }
        else
        {
            fprintf(file, ";;;;;;;;;;;;\n");
        }
    }
    printf("Berhasil menyimpan data di folder data %s!\n", nama_folder_tutup);

    fclose(file);
}
