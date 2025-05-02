#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

#define MAX_USER 100
#define MAX_CAPACITY 100
#define MAX_SIZE 51

typedef enum
{
    L,
    REGISTER,
    LOGOUT,
    LOGIN,
    HELP,
    LIHAT_DENAH,
    LIHAT_USER,
    CARI_USER,
    CARI_PASIEN,
    LIHAT_SEMUA_ANTRIAN,
    TAMBAH_DOKTER,
    ASSIGN_DOKTER,
    DIAGNOSIS,
    NGOBATIN,
    PULANGDOK,
    DAFTAR_CHECKUP,
    ANTRIAN,
    MINUM_OBAT,
    PENAWAR,
    EXIT
} perintah;

typedef enum
{
    MANAGER,
    DOKTER,
    PASIEN
} role;

typedef struct
{
    int id;
    char username[50];
    char password[50];
    char role[10];
    char riwayat_penyakit[];
} Pengguna;

typedef struct
{
    Pengguna *data;
    int jumlah;
    int kapasitas;
} DatabasePengguna;

typedef struct
{
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    int saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int kadar_kolestrol_ldl;
    int trombosit;
} DataKesehatan;

typedef struct
{
    Pengguna *p;
    DataKesehatan kesehatan;
} Pasien;

typedef struct
{
    Pasien *data;
    int jumlah;
    int kapasitas;
} DatabasePasien;

void CreateDatabase(DatabasePengguna *db)
{
    db->data = (Pengguna *)malloc(sizeof(Pengguna) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void AddNewUser(DatabasePengguna *db, Pengguna pengguna_baru)
{
    if (db->jumlah >= db->kapasitas)
    {
        db->kapasitas *= 2;
        db->data = realloc(db->data, sizeof(Pengguna) * db->kapasitas);
    }
    db->data[db->jumlah++] = pengguna_baru;
}

int SearchUser(DatabasePengguna *db, const char *username)
{
    for (int i = 0; i < db->jumlah; i++)
    {
        if (strcmp(db->data[i].username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void CreateDatabasePasien(DatabasePasien *dp)
{
    dp->data = malloc(sizeof(Pasien) * MAX_CAPACITY);
    dp->jumlah = 0;
    dp->kapasitas = MAX_CAPACITY;
}

void AddNewPasien(DatabasePasien *dp, Pasien pasien_baru)
{
    if (dp->jumlah >= dp->kapasitas)
    {
        dp->kapasitas *= 2;
        dp->data = realloc(dp->data, sizeof(Pasien) * dp->kapasitas);
    }

    dp->data[dp->jumlah++] = pasien_baru;
}

int SearchPasien(DatabasePasien *dp, const char *username)
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        if (strcmp(dp->data[i].p->username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

char *ParsingBuffer(const char *buffer)
{
    static char token[MAX_SIZE];
    const char *ptr = buffer;
    int idx_token = 0;

    while (*ptr != '\0' && *ptr != ';')
    {
        token[idx_token++] = *ptr;
        if (idx_token >= MAX_SIZE - 1)
        {
            token[MAX_SIZE - 1] = '\0';
            break;
        }
        ptr++;
    }

    token[idx_token] = '\0';

    return (*ptr == ';') ? token : NULL;
}

void LoadUsers(DatabasePengguna *pengguna, DatabasePasien *pasien)
{
    FILE *file = fopen("file/user.csv", "r");
    if (file == NULL)
    {
        printf("File user.csv tidak ditemukan.\n");
        return;
    }

    char buffer[MAX_CAPACITY];
    int isHeader = 1;
    int count = 0;
    int count_pasien = 0;

    while (fgets(buffer, sizeof(buffer), file))
    {
        if (isHeader)
        {
            isHeader = 0;
            continue;
        }

        char *token = ParsingBuffer(buffer);

        Pengguna user;
        user.id = atoi(token);

        AddNewUser(pengguna, user);

        if (token != NULL)
        {
            pengguna->data[count].id = atoi(token);

            token = ParsingBuffer(buffer);
            strcpy(pengguna->data[count].username, token);

            token = ParsingBuffer(buffer);
            strcpy(pengguna->data[count].password, token);

            token = ParsingBuffer(buffer);
            strcpy(pengguna->data[count].role, token);

            if (strcmp(token, "Pasien") == 0)
            {
                if (count_pasien >= MAX_CAPACITY)
                {
                    pasien->kapasitas *= 2;
                    pasien->data = realloc(pasien->data, sizeof(Pasien) * pasien->kapasitas);
                }

                Pasien p;
                p.p = &pengguna->data[pengguna->jumlah - 1];

                pasien->data[count_pasien].p = &pengguna->data[count];

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.suhu_tubuh = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.tekanan_darah_sistolik = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.tekanan_darah_diastolik = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.detak_jantung = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.saturasi_oksigen = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.kadar_gula_darah = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.berat_badan = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.tinggi_badan = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.kadar_kolesterol = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.kadar_kolestrol_ldl = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.trombosit = atoi(token);

                count_pasien++;

                pasien->data[pasien->jumlah++] = p;
            }
            count++;
        }
    }

    fclose(file);
}

void SaveUsersToCSV(const char *filename, DatabasePengguna *users, DatabasePasien *pasiens)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file %s untuk penulisan.\n", filename);
        return;
    }

    fprintf(file, "id;username;password;role;suhu;sys;dias;hr;spo2;gula;bb;tb;kolesterol;ldl;trombosit\n");

    for (int i = 0; i < users->jumlah; i++)
    {
        Pengguna *u = &users->data[i];
        fprintf(file, "%d;%s;%s;%s", u->id, u->username, u->password, u->role);

        if (strcmp(u->role, "Pasien") == 0)
        {
            for (int j = 0; j < pasiens->jumlah; j++)
            {
                if (pasiens->data[j].p == u)
                {
                    DataKesehatan *k = &pasiens->data[j].kesehatan;
                    fprintf(file, ";%.1f;%d;%d;%d;%d;%.1f;%.1f;%.1f;%.1f;%d;%d",
                            k->suhu_tubuh, k->tekanan_darah_sistolik, k->tekanan_darah_diastolik,
                            k->detak_jantung, k->saturasi_oksigen, k->kadar_gula_darah,
                            k->berat_badan, k->tinggi_badan, k->kadar_kolesterol,
                            k->kadar_kolestrol_ldl, k->trombosit);
                    break;
                }
            }
        }

        fprintf(file, "\n");
    }

    fclose(file);
}

void Login(DatabasePengguna *db, int *status_login)
{
    if (*status_login == 0)
    {
        printf(">>> Login\n");

        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        int found = SearchUser(db, username);
        if (found == -1)
        {
            printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s\n", username);
        }
        else if (db->data[found].password == password)
        {
            if (db->data[found].role == "Pasien")
            {
                printf("Selamat datang Manager %s!\n", username);
            }
            else if (db->data[found].role == "Manager")
            {
                printf("Selamat datang Dokter %s!\n", username);
            }
            else if (db->data[found].role == "Pasien")
            {
                printf("Selamat datang, %s! Ada keluhan apa?\n", username);
            }
            *status_login = 1;
        }
        else
        {
            printf("Password salah untuk pengguna bernama %s!\n", username);
        }
    }
    else
    {
        printf("Anda sudah login, silakan logout terlebih dahulu!\n");
    }
}

void Register(DatabasePasien *dp, DatabasePengguna *db)
{
    printf(">>> Register\n");
    char username[50], password[50];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    if (SearchPesien(dp, username) != -1)
    {
        printf("Registrasi gagal! Pasien dengan nama Denis sudah terdaftar.");
    }
    else
    {
        Pengguna pengguna_baru;
        pengguna_baru.id = db->jumlah + 1;
        strcpy(pengguna_baru.username, username);
        strcpy(pengguna_baru.password, password);

        addNewUser(db, pengguna_baru);
        printf("Selamat datang, %s! Ada keluhan apa?\n", username);
    }
}
