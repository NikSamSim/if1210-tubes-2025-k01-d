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
    char riwayat_penyakit[50];
} pengguna;

typedef struct
{
    pengguna *data;
    int jumlah;
    int kapasitas;
} databasePengguna;

typedef struct
{
    pengguna *data;
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    int saturasi_oksigen;
    float kadar_gula_darah;
    float berat_badan;
    float tinggi_badan;
    float kadar_kolesterol;
} pasien;

typedef struct
{
    pasien *data;
    int jumlah;
    int kapasitas;
} databasePasien;

typedef struct
{
    pengguna *data;
    int ruang;
} dokter;

typedef struct
{
    dokter *data;
    int jumlah;
    int kapasitas;
} databaseDokter;

typedef struct
{
    pengguna *dokter;
    int id_pasien[MAX_CAPACITY];
    int jumlah_pasien;
} ruangan;

typedef struct
{
    int baris;
    int kolom;
    int kapasitas_ruangan;
    ruangan **grid;
} denah;

#endif
