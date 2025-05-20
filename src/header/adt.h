#ifndef ADT_H
#define ADT_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USER 100
#define MAX_CAPACITY 100
#define MAX_SIZE 51
#define MAX_ANTRIAN 100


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

typedef struct {
    int data[MAX_ANTRIAN]; 
    int front;
    int rear;
    int size;
} Queue;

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