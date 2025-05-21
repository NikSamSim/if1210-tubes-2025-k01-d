#ifndef ADT_H
#define ADT_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IDX_UNDEFF -1

#define MAX_CAPACITY 100
#define MAX_STRING 50
#define MAX_USER 100
#define MAX_SIZE 51
#define MAX_ANTRIAN 100
#define MAX_STACK 100
#define MAX_MAP 100

#define IdxTop(s) (s).idx_top
#define DataTop(s) (s).data[(s).idx_top]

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

typedef int address;

typedef struct
{
    int id;
    char username[50];
    char password[50];
    char role[10];
    char riwayat_penyakit[50];
} Pengguna;

typedef struct
{
    Pengguna *pengguna;
    int jumlah;
    int kapasitas;
} DatabasePengguna;

typedef struct
{
    Pengguna *data;
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int kadar_kolesterol_ldl;
    int trombosit;
} Pasien;

typedef struct
{
    int id_penyakit;
    char nama_penyakit[50];
    float suhu_tubuh_min;
    float suhu_tubuh_max;
    int tekanan_darah_sistolik_min;
    int tekanan_darah_sistolik_max;
    int tekanan_darah_diastolik_min;
    int tekanan_darah_diastolik_max;
    int detak_jantung_min;
    int detak_jantung_max;
    float saturasi_oksigen_min;
    float saturasi_oksigen_max;
    int kadar_gula_darah_min;
    int kadar_gula_darah_max;
    float berat_badan_min;
    float berat_badan_max;
    int tinggi_badan_min;
    int tinggi_badan_max;
    int kadar_kolesterol_min;
    int kadar_kolesterol_max;
    int trombosit_min;
    int trombosit_max;
} Penyakit;

typedef struct
{
    int id;
    char nama[100];
} Obat;

typedef struct
{
    Obat *data;
    int jumlah;
    int kapasitas;
} DatabaseObat;

typedef struct
{
    Penyakit *data;
    int jumlah;
    int kapasitas;
} DatabasePenyakit;

typedef struct
{
    Pasien *pasien;
    int jumlah;
    int kapasitas;
} DatabasePasien;

typedef struct
{
    Pengguna *data;
    int ruang;
} Dokter;

typedef struct
{
    Dokter *dokter;
    int jumlah;
    int kapasitas;
} DatabaseDokter;

typedef struct adt
{
    Pengguna data;
} Manager;

typedef struct
{
    int data[MAX_ANTRIAN];
    int front;
    int rear;
    int size;
} Queue;

typedef struct
{
    char *data[MAX_STACK];
    int idx_top;
} Stack;

typedef struct
{
    char *key;
    char **values;
    int values_count;
} MapEntry;

typedef struct
{
    MapEntry data[MAX_MAP];
    int count;
} Map;

typedef struct
{
    Pengguna *dokter;
    int id_pasien[MAX_CAPACITY];
    int jumlah_pasien;
    Queue antrian;
} Ruangan;

typedef struct
{
    int baris;
    int kolom;
    int kapasitas_ruangan;
    Ruangan **grid;
} Denah;

#endif