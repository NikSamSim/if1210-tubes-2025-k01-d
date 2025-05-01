#ifndef ADT_H
#define ADT_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void CreateDatabase(DatabasePengguna *db);

void AddNewUser(DatabasePengguna *db, Pengguna pengguna_baru);

int SearchUser(DatabasePengguna *db, const char *username);

#endif // ADT_H
