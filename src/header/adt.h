#ifndef ADT_H
#define ADT_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"

#define IDX_UNDEFF -1

#define MAX_CAPACITY 100
#define MAX_STRING 50
#define MAX_USER 100
#define MAX_SIZE 51
#define MAX_ANTRIAN 100
#define MAX_STACK 100
#define MAX_MAP 100
#define MAX_LIST 100

#define IdxTop(s) (s).idx_top
#define DataTop(s) (s).data[(s).idx_top]

typedef int adb_dokterress;

/* ********** Definisi ADT Pengguna ********** */
typedef struct
{
    int id;
    char username[50];
    char password[50];
    char role[10];
    float banarich;
} Pengguna;

/* ********** Definisi ADT DatabasePengguna ********** */
typedef struct
{
    Pengguna *pengguna;
    int jumlah;
    int kapasitas;
} DatabasePengguna;

/* ********** Definisi ADT Obat ********** */
typedef struct
{
    int id;
    char nama[100];
} Obat;

/* ********** Definisi ADT ListObat ********** */
typedef struct
{
    Obat *data;
    int jumlah;
    int kapasitas;
} ListObat;

/* ********** Definisi ADT DatabaseObat ********** */
typedef struct
{
    Obat *data;
    int jumlah;
    int kapasitas;
} DatabaseObat;

/* ********** Definisi ADT Linked List ********** */
typedef struct LinkedListInt
{
    int infoint;
    struct LinkedListInt *next;
} LinkedListInt;

/* ********** Definisi ADT Queue ********** */
typedef struct
{
    LinkedListInt *idx_head;
    LinkedListInt *idx_tail;
    int size;
} Queue;

/* ********** Definisi ADT Stack ********** */
typedef struct
{
    Obat *data[MAX_STACK];
    int idx_top;
} Stack;

/* ********** Definisi ADT Penyakit ********** */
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
    float kadar_gula_darah_min;
    float kadar_gula_darah_max;
    float berat_badan_min;
    float berat_badan_max;
    int tinggi_badan_min;
    int tinggi_badan_max;
    int kadar_kolesterol_min;
    int kadar_kolesterol_max;
    int trombosit_min;
    int trombosit_max;
} Penyakit;

/* ********** Definisi ADT DatabasePenyakit ********** */
typedef struct
{
    Penyakit *data;
    int jumlah;
    int kapasitas;
} DatabasePenyakit;

/* ********** Definisi ADT MapEntry ********** */
typedef struct
{
    int id_penyakit;
    ListObat list_obat;
} MapEntry;

/* ********** Definisi ADT Map ********** */
typedef struct
{
    MapEntry data[MAX_MAP];
    int nEff;
} MapObatPenyakit;

/* ************ Definisi ADT Pasien ************ */
typedef struct
{
    Pengguna *data;
    char riwayat_penyakit[50];
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int trombosit;
    Stack perut;
    ListObat inventory;
    int nyawa;
    boolean status_checkup;
} Pasien;

/* ************ Definisi ADT Database Pasien ************ */
typedef struct
{
    Pasien *pasien;
    int jumlah;
    int kapasitas;
} DatabasePasien;

/* ********** Definisi ADT Dokter ********** */
typedef struct
{
    Pengguna *data;
    int ruang;
    int aura;
    int biaya;
} Dokter;

/* ********** Definisi ADT DatabaseDokter ********** */
typedef struct
{
    Dokter *dokter;
    int jumlah;
    int kapasitas;
} DatabaseDokter;

/* ********** Definisi ADT Manager ********** */
typedef struct adt
{
    Pengguna *data;
} Manager;

/* ********** Definisi ADT Ruangan ********** */
typedef struct
{
    Dokter *dokter;
    Queue antrian;
    Queue pasien;
} Ruangan;

/* ********** Definisi ADT Matrix Denah ********** */
typedef struct
{
    int baris;
    int kolom;
    int kapasitas_ruangan;
    int kapasitas_antrian;
    Ruangan **grid;
} Denah;

#endif