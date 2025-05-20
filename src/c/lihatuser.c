#include "adt.h"
#include <stdio.h>
#include <string.h>

int bandingkanNama(const char *a, const char *b) {
    return strcmp(a, b);
}

void tukar(Pengguna *a, Pengguna *b) {
    Pengguna temp = *a;
    *a = *b;
    *b = temp;
}

void urutkan(Pengguna arr[], int n, int mode, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int hasil;
            if (mode == 1) hasil = arr[j].id - arr[j + 1].id;
            else hasil = bandingkanNama(arr[j].username, arr[j + 1].username);

            if ((ascending && hasil > 0) || (!ascending && hasil < 0)) {
                tukar(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void deskripsiSort(int mode, int order, const char *tipe) {
    printf("\nMenampilkan %s dengan ", tipe);
    if (mode == 1) printf("ID terurut ");
    else printf("nama terurut ");

    if (order == 1) printf("ascending...\n");
    else printf("descending...\n");
}

void lihatUser(DatabasePengguna db) {
    int mode, order;
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    Pengguna temp[MAX_USER];
    for (int i = 0; i < db.jumlah; i++) {
        temp[i] = db.pengguna[i];
    }

    urutkan(temp, db.jumlah, mode, order == 1);
    deskripsiSort(mode, order, "semua pengguna");

    printf("ID  | Nama       | Role       | Penyakit\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < db.jumlah; i++) {
        printf("%-3d | %-10s | %-10s | %s\n",
               temp[i].id,
               temp[i].username,
               temp[i].role,
               strlen(temp[i].riwayat_penyakit) > 0 ? temp[i].riwayat_penyakit : "-");
    }
}

void lihatPasien(DatabasePengguna db) {
    int mode, order;
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    Pengguna temp[MAX_USER];
    int count = 0;
    for (int i = 0; i < db.jumlah; i++) {
        if (strcmp(db.pengguna[i].role, "pasien") == 0) {
            temp[count++] = db.pengguna[i];
        }
    }

    urutkan(temp, count, mode, order == 1);
    deskripsiSort(mode, order, "pasien");

    printf("ID  | Nama       | Penyakit\n");
    printf("-------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-3d | %-10s | %s\n",
               temp[i].id,
               temp[i].username,
               strlen(temp[i].riwayat_penyakit) > 0 ? temp[i].riwayat_penyakit : "-");
    }
}

void lihatDokter(DatabasePengguna db) {
    int mode, order;
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    Pengguna temp[MAX_USER];
    int count = 0;
    for (int i = 0; i < db.jumlah; i++) {
        if (strcmp(db.pengguna[i].role, "dokter") == 0) {
            temp[count++] = db.pengguna[i];
        }
    }

    urutkan(temp, count, mode, order == 1);
    deskripsiSort(mode, order, "dokter");

    printf("ID  | Nama\n");
    printf("----------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-3d | %-10s\n", temp[i].id, temp[i].username);
    }
}
