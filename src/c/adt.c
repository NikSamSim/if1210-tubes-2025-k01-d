#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

#define MAX_USER 100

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
} status;

typedef struct
{
    char *username[50];
    char *password[50];
    status status;
} pengguna;

typedef struct
{
    pengguna user[MAX_USER];
    int pengguna_terdaftar;
} databasePengguna;
