#include "function.h"
#include "adt.h"
#include "Boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void daftarCheckup(Denah *d, DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login) {
    if (!*status_login) {
        printf("Anda harus login terlebih dahulu untuk melakukan checkup.\n");
        return;
    }
    if (strcmp(current_user->role, "pasien") != 0) {
        printf("Fitur ini hanya untuk pasien.\n");
        return;
    }

    int dokter_tersedia = 0;
    for (int i = 0; i < d->baris; i++) {
        for (int j = 0; j < d->kolom; j++) {
            Ruangan *r = &d->grid[i][j];
            if (r->dokter != NULL && (r->jumlah_pasien < d->kapasitas_ruangan || r->jumlah_antrian < d->kapasitas_antrian)) {
                dokter_tersedia = 1;
                break;
            }
        }
        if (dokter_tersedia) break;
    }
    if (!dokter_tersedia) {
        printf("Semua dokter sudah penuh antriannya. Anda tidak dapat mendaftar check-up saat ini.\n");
        return;
    }

    int idx_pasien = searchPasien(dp, current_user->username);
    if (idx_pasien == -1) {
        printf("Data pasien tidak ditemukan.\n");
        return;
    }
    if (dp->pasien[idx_pasien].status_checkup == 1) {
        printf("Anda sudah terdaftar dalam antrian check-up!\n");
        printf("Silakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
        return;
    }

    
    float suhu_tubuh;
    int tekanan_sistolik, tekanan_diastolik, detak_jantung, kadar_gula, kadar_kolesterol, kadar_kolesterol_ldl, trombosit, tinggi_badan;
    float berat_badan, saturasi_oksigen;

    printf("Silakan masukkan data check-up Anda:\n");
    do {
        printf("Suhu Tubuh (Celcius): ");
        scanf("%f", &suhu_tubuh);
        if (suhu_tubuh <= 0) printf("Suhu tubuh harus berupa angka positif!\n");
    } while (suhu_tubuh <= 0);

    do {
        printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
        scanf("%d %d", &tekanan_sistolik, &tekanan_diastolik);
        if (tekanan_sistolik <= 0 || tekanan_diastolik <= 0) printf("Tekanan darah harus berupa angka positif!\n");
    } while (tekanan_sistolik <= 0 || tekanan_diastolik <= 0);

    do {
        printf("Detak Jantung (bpm): ");
        scanf("%d", &detak_jantung);
        if (detak_jantung <= 0) printf("Detak jantung harus berupa angka positif!\n");
    } while (detak_jantung <= 0);

    do {
        printf("Saturasi Oksigen (%%): ");
        scanf("%f", &saturasi_oksigen);
        if (saturasi_oksigen <= 0) printf("Saturasi oksigen harus berupa angka positif!\n");
    } while (saturasi_oksigen <= 0);

    do {
        printf("Kadar Gula Darah (mg/dL): ");
        scanf("%d", &kadar_gula);
        if (kadar_gula <= 0) printf("Kadar gula darah harus berupa angka positif!\n");
    } while (kadar_gula <= 0);

    do {
        printf("Berat Badan (kg): ");
        scanf("%f", &berat_badan);
        if (berat_badan <= 0) printf("Berat badan harus berupa angka positif!\n");
    } while (berat_badan <= 0);

    do {
        printf("Tinggi Badan (cm): ");
        scanf("%d", &tinggi_badan);
        if (tinggi_badan <= 0) printf("Tinggi badan harus berupa angka positif!\n");
    } while (tinggi_badan <= 0);

    do {
        printf("Kadar Kolestrol (mg/dL): ");
        scanf("%d", &kadar_kolesterol);
        if (kadar_kolesterol <= 0) printf("Kadar kolestrol harus berupa angka positif!\n");
    } while (kadar_kolesterol <= 0);

    do {
        printf("Kadar Kolestrol LDL (mg/dL): ");
        scanf("%d", &kadar_kolesterol_ldl);
        if (kadar_kolesterol_ldl <= 0) printf("Kadar kolestrol LDL harus berupa angka positif!\n");
    } while (kadar_kolesterol_ldl <= 0);

    do {
        printf("Trombosit (ribu/uL): ");
        scanf("%d", &trombosit);
        if (trombosit <= 0) printf("Trombosit harus berupa angka positif!\n");
    } while (trombosit <= 0);

    Pasien *pasien = &dp->pasien[idx_pasien];
    pasien->suhu_tubuh = suhu_tubuh;
    pasien->tekanan_darah_sistolik = tekanan_sistolik;
    pasien->tekanan_darah_diastolik = tekanan_diastolik;
    pasien->detak_jantung = detak_jantung;
    pasien->saturasi_oksigen = saturasi_oksigen;
    pasien->kadar_gula_darah = kadar_gula;
    pasien->berat_badan = berat_badan;
    pasien->tinggi_badan = tinggi_badan;
    pasien->kadar_kolesterol = kadar_kolesterol;
    pasien->kadar_kolesterol_ldl = kadar_kolesterol_ldl;
    pasien->trombosit = trombosit;

    printf("\nBerikut adalah daftar dokter yang tersedia:\n");
    int pilihan_dokter = -1, count = 0;
    int ruangan_tersedia[100][2];
    for (int i = 0; i < d->baris; i++) {
        for (int j = 0; j < d->kolom; j++) {
            Ruangan *r = &d->grid[i][j];
            if (r->dokter != NULL) {
                printf("%d. Dr. %s - Ruangan %c%d (Antrian: %d orang)\n", count + 1, r->dokter->username, 'A' + i, j + 1, r->jumlah_pasien+r->jumlah_antrian);
                ruangan_tersedia[count][0] = i;
                ruangan_tersedia[count][1] = j;
                count++;
            }
        }
    }
    if (count == 0) {
        printf("Tidak ada dokter yang tersedia saat ini.\n");
        return;
    }
    do {
        printf("Pilih dokter (1-%d): ", count);
        scanf("%d", &pilihan_dokter);
    } while (pilihan_dokter < 1 || pilihan_dokter > count);

    int row = ruangan_tersedia[pilihan_dokter - 1][0];
    int col = ruangan_tersedia[pilihan_dokter - 1][1];
    Ruangan *ruangan = &d->grid[row][col];

    if (ruangan->jumlah_pasien < d->kapasitas_ruangan) {
        enqueue(&ruangan->pasien, pasien->data->id);
        ruangan->jumlah_pasien++;
        pasien->status_checkup = 1;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda langsung masuk ke dalam ruangan Dr. %s di ruangan %c%d.\n", ruangan->dokter->username, 'A' + row, col + 1);
        printf("Posisi antrian Anda: %d\n", ruangan->jumlah_pasien);
    }
    else {
        if (ruangan->jumlah_antrian >= d->kapasitas_antrian) {
            printf("Antrian luar ruangan pada dokter ini sudah penuh. Silakan pilih dokter lain.\n");
            return;
        }
        enqueue(&ruangan->antrian, pasien->data->id);
        ruangan->jumlah_antrian++;
        pasien->status_checkup = 1;
        int posisi_luar = 1;
        LinkedListInt *curr = ruangan->antrian.idxHead;
        while (curr != NULL) {
            if (curr->infoint == pasien->data->id) break;
            posisi_luar++;
            curr = curr->next;
        }
        int posisi_total = ruangan->jumlah_pasien + posisi_luar;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda terdaftar pada antrian luar ruangan Dr. %s di ruangan %c%d.\n", ruangan->dokter->username, 'A' + row, col + 1);
        printf("Posisi antrian Anda: %d\n", posisi_total);
    }
}