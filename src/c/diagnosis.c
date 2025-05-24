#include <stdio.h>
#include <string.h>
#include <stdlib.h> 
#include "adt.h"      
#include "function.h" 
#include "boolean.h"  

void diagnosisPasien(Pengguna *current_user, Denah *denahRumahSakit, DatabaseDokter *dbDokter, DatabasePasien *dbPasien, DatabasePengguna *dbPengguna, DatabasePenyakit *dbPenyakit) {
    if (strcmp(current_user->role, "dokter") == 0){

        if (strcmp(current_user->role, "dokter") != 0) {
            printf("Akses ditolak: Anda bukan dokter.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        //1. Cek dokter
        int doctorRoomRow = -1;
        int doctorRoomCol = -1;

        Dokter *dokterInfo = NULL;
        for (int i = 0; i < dbDokter->jumlah; i++) {
            if (dbDokter->dokter[i].data->id == current_user->id) {
                dokterInfo = &dbDokter->dokter[i];
                break;
            }
        }

        if (dokterInfo == NULL) {
            printf("Error: Data dokter tidak ditemukan.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        int foundRoom = 0;
        for (int r = 0; r < denahRumahSakit->baris; r++) {
            for (int c = 0; c < denahRumahSakit->kolom; c++) {
                if (denahRumahSakit->grid[r][c].dokter != NULL && 
                    denahRumahSakit->grid[r][c].dokter->id ==   current_user->id) { 
                    doctorRoomRow = r;
                    doctorRoomCol = c;
                    foundRoom = 1;
                    break;
                }
            }
            if (foundRoom) break;
        }

        if (!foundRoom) {
            printf("Dokter tidak berada di ruangan manapun.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        //2. Cek Pasien
        Ruangan *currentRoom = &denahRumahSakit->grid[doctorRoomRow][doctorRoomCol];

        if (isQueueEmpty(&currentRoom->pasien)) {
            printf("Tidak ada pasien yang sedang diobati di ruangan ini.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        int patientId = currentRoom->pasien.idxHead->infoint;
        if(patientId != IDX_UNDEFF){
            //3. Memulai diagnosis
            Pasien *pasien = &dbPasien->pasien[patientId];
            Pengguna *penggunaPasien = pasien->data;
            printf("Memulai proses diagnosis untuk pasien: %s (ID: %d)\n", penggunaPasien->username, penggunaPasien->id);
            printf("Data kondisi pasien:\n");
            printf("  Suhu Tubuh: %.2f C\n", pasien->suhu_tubuh);
            printf("  Tekanan Darah: %d/%d mmHg\n", pasien->tekanan_darah_sistolik, pasien->tekanan_darah_diastolik);
            printf("  Detak Jantung: %d bpm\n", pasien->detak_jantung);
            printf("  Saturasi Oksigen: %.2f %%\n", pasien->saturasi_oksigen);
            printf("  Kadar Gula Darah: %d mg/dL\n", pasien->kadar_gula_darah);
            printf("  Berat Badan: %.2f kg\n", pasien->berat_badan);
            printf("  Tinggi Badan: %d cm\n", pasien->tinggi_badan);
            printf("  Kadar Kolesterol: %d mg/dL\n", pasien->kadar_kolesterol);
            printf("  Trombosit: %d /uL\n", pasien->trombosit);
            printf("--------------------------------------------------\n");

            boolean terdiagnosis = FALSE;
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
                if (kondisiCocok) {
                    strncpy(pasien->riwayat_penyakit, penyakit.nama_penyakit, sizeof(pasien->riwayat_penyakit) - 1);
                    pasien->riwayat_penyakit[sizeof(pasien->riwayat_penyakit) - 1] = '\0';

                    printf("Pasien %s (ID: %d) terdiagnosis %s!\n", penggunaPasien->username, penggunaPasien->id, penyakit.nama_penyakit);
                    terdiagnosis = TRUE;
                    break;
                }
            }
            if (!terdiagnosis) {
                printf("Pasien %s (ID: %d) tidak terdiagnosis penyakit apapun.\n", penggunaPasien->username, penggunaPasien->id);
                strncpy(pasien->riwayat_penyakit, "Tidak terdiagnosis", sizeof(pasien->riwayat_penyakit) - 1);
                pasien->riwayat_penyakit[sizeof(pasien->riwayat_penyakit) - 1] = '\0';
            }
        }
    } 
}