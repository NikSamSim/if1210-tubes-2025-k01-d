#include <stdio.h>
#include <string.h>
#include <stdlib.h> 
#include "adt.h"      
#include "function.h" 
#include "boolean.h"  

void diagnosisPasienDariAntrian(Queue *antrianPasien, DatabasePasien *dbPasien, DatabasePengguna *dbPengguna, DatabasePenyakit *dbPenyakit) {
    if (isQueueEmpty(antrianPasien)) { 
        printf("Antrian pasien kosong. Tidak ada pasien untuk didiagnosis.\n");
        return;
    }

    // Mengambil indeks pasien dari antrian.
    int pasienIndex = dequeue(antrianPasien);
    if (pasienIndex < 0 || pasienIndex >= antrianPasien->size) { 
        printf("Error: Indeks pasien (%d) dari antrian tidak valid.\n", pasienIndex);
        return;
    }

    Pasien *pasien = &dbPasien->pasien[pasienIndex];
    Pengguna *penggunaPasien = pasien->data;

    if (penggunaPasien == NULL) {
        printf("Error: Data pengguna tidak terkait dengan pasien (indeks %d).\n", pasienIndex);
        return;
    }

    printf("Memulai proses diagnosis untuk pasien: %s (ID: %d)\n", penggunaPasien->username, penggunaPasien->id);

    boolean terdiagnosis = FALSE;
    // Iterasi setiap penyakit
    for (int i = 0; i < dbPenyakit->jumlah; i++) {
        Penyakit penyakit = dbPenyakit->data[i];
        boolean kondisiCocok = TRUE; 

        if (!(pasien->suhu_tubuh >= penyakit.suhu_tubuh_min && pasien->suhu_tubuh <= penyakit.suhu_tubuh_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->tekanan_darah_sistolik >= penyakit.tekanan_darah_sistolik_min && pasien->tekanan_darah_sistolik <= penyakit.tekanan_darah_sistolik_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->tekanan_darah_diastolik >= penyakit.tekanan_darah_diastolik_min && pasien->tekanan_darah_diastolik <= penyakit.tekanan_darah_diastolik_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->detak_jantung >= penyakit.detak_jantung_min && pasien->detak_jantung <= penyakit.detak_jantung_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->saturasi_oksigen >= penyakit.saturasi_oksigen_min && pasien->saturasi_oksigen <= penyakit.saturasi_oksigen_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !((float)pasien->kadar_gula_darah >= penyakit.kadar_gula_darah_min && (float)pasien->kadar_gula_darah <= penyakit.kadar_gula_darah_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->berat_badan >= penyakit.berat_badan_min && pasien->berat_badan <= penyakit.berat_badan_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->tinggi_badan >= penyakit.tinggi_badan_min && pasien->tinggi_badan <= penyakit.tinggi_badan_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->kadar_kolesterol >= penyakit.kadar_kolesterol_min && pasien->kadar_kolesterol <= penyakit.kadar_kolesterol_max)) {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->trombosit >= penyakit.trombosit_min && pasien->trombosit <= penyakit.trombosit_max)) {
            kondisiCocok = FALSE;
        }
        // Smua kondisi terpenuhi 
        if (kondisiCocok) {
            // Salin nama penyakit ke riwayat penyakit pasien
            strncpy(pasien->riwayat_penyakit, penyakit.nama_penyakit, sizeof(pasien->riwayat_penyakit) - 1);
            pasien->riwayat_penyakit[sizeof(pasien->riwayat_penyakit) - 1] = '\0';

            printf("Pasien %s (ID: %d) terdiagnosis %s!\n", penggunaPasien->username, penggunaPasien->id, penyakit.nama_penyakit);
            terdiagnosis = TRUE;
            break; // Hentikan pencarian karena penyakit pertama yang cocok sudah ditemukan
        }
    }

    if (!terdiagnosis) {
        printf("Pasien %s (ID: %d) tidak terdiagnosis penyakit apapun.\n", penggunaPasien->username, penggunaPasien->id);
        // Opsional: set riwayat_penyakit menjadi "Tidak terdiagnosis" atau biarkan kosong/sebelumnya.
        strncpy(pasien->riwayat_penyakit, "Tidak terdiagnosis", sizeof(pasien->riwayat_penyakit) - 1);
        pasien->riwayat_penyakit[sizeof(pasien->riwayat_penyakit) - 1] = '\0';
    }
}