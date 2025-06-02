/* File : pemeriksaan_pasien.h */
/* Berisi fungsi pemeriksaan pasien: pendaftaran check-up & diagnosis pasien */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* *** Pendaftaran Check-Up *** */

/* I.S. :
   - current_user adalah pasien yang sedang login
   - status_login = true
   - Database pengguna, pasien, dan denah telah dimuat dengan benar
   - Pasien belum berada dalam antrian check-up
   */
/* F.S. :
   - Jika pasien belum terdaftar: ID pasien dimasukkan ke antrian ruangan yang sesuai pada denah
   - Jika pasien sudah terdaftar: tidak terjadi perubahan, hanya menampilkan pesan
*/
/* Proses : Mendaftarkan pasien (yang sedang login) ke dalam antrian check-up sesuai ruangan dokter pada denah */
void daftarCheckup(Denah *d, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Pengguna *current_user, Manager *manager, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

    int idx_pasien = searchPasienByUsername(db_pasien, current_user->username);

    if (idx_pasien == IDX_UNDEFF)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }

    Pasien *pasien = &db_pasien->pasien[idx_pasien];

    int dokter_tersedia = 0;
    for (int i = 0; i < d->baris; i++)
    {
        for (int j = 0; j < d->kolom; j++)
        {
            Ruangan *r = &d->grid[i][j];
            if (r->dokter != NULL && (r->pasien.size < d->kapasitas_ruangan || r->antrian.size < d->kapasitas_antrian))
            {
                dokter_tersedia = 1;
                break;
            }
        }
        if (dokter_tersedia)
            break;
    }

    if (pasien->status_checkup == TRUE)
    {
        printf("\nAnda sudah terdaftar dalam antrian check-up!\n");
        printf("Silakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
        return;
    }

    if (!dokter_tersedia)
    {
        printf("\nSemua dokter sudah penuh antriannya. Anda tidak dapat mendaftar check-up saat ini.\n");
        return;
    }

    float suhu_tubuh;
    int tekanan_sistolik, tekanan_diastolik, detak_jantung, kadar_gula, kadar_kolesterol, trombosit, tinggi_badan;
    float berat_badan, saturasi_oksigen;

    printf("\nSilakan masukkan data check-up Anda:\n");
    do
    {
        printf("Suhu Tubuh (Celcius): ");
        scanf("%f", &suhu_tubuh);
        if (suhu_tubuh <= 0)
            printf("Suhu tubuh harus berupa angka positif!\n");
    } while (suhu_tubuh <= 0);

    do
    {
        printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
        scanf("%d %d", &tekanan_sistolik, &tekanan_diastolik);
        if (tekanan_sistolik <= 0 || tekanan_diastolik <= 0)
            printf("Tekanan darah harus berupa angka positif!\n");
    } while (tekanan_sistolik <= 0 || tekanan_diastolik <= 0);

    do
    {
        printf("Detak Jantung (bpm): ");
        scanf("%d", &detak_jantung);
        if (detak_jantung <= 0)
            printf("Detak jantung harus berupa angka positif!\n");
    } while (detak_jantung <= 0);

    do
    {
        printf("Saturasi Oksigen (%%): ");
        scanf("%f", &saturasi_oksigen);
        if (saturasi_oksigen <= 0)
            printf("Saturasi oksigen harus berupa angka positif!\n");
    } while (saturasi_oksigen <= 0);

    do
    {
        printf("Kadar Gula Darah (mg/dL): ");
        scanf("%d", &kadar_gula);
        if (kadar_gula <= 0)
            printf("Kadar gula darah harus berupa angka positif!\n");
    } while (kadar_gula <= 0);

    do
    {
        printf("Berat Badan (kg): ");
        scanf("%f", &berat_badan);
        if (berat_badan <= 0)
            printf("Berat badan harus berupa angka positif!\n");
    } while (berat_badan <= 0);

    do
    {
        printf("Tinggi Badan (cm): ");
        scanf("%d", &tinggi_badan);
        if (tinggi_badan <= 0)
            printf("Tinggi badan harus berupa angka positif!\n");
    } while (tinggi_badan <= 0);

    do
    {
        printf("Kadar Kolestrol (mg/dL): ");
        scanf("%d", &kadar_kolesterol);
        if (kadar_kolesterol <= 0)
            printf("Kadar kolestrol harus berupa angka positif!\n");
    } while (kadar_kolesterol <= 0);

    do
    {
        printf("Trombosit (ribu/uL): ");
        scanf("%d", &trombosit);
        if (trombosit <= 0)
            printf("Trombosit harus berupa angka positif!\n");
    } while (trombosit <= 0);

    pasien->suhu_tubuh = suhu_tubuh;
    pasien->tekanan_darah_sistolik = tekanan_sistolik;
    pasien->tekanan_darah_diastolik = tekanan_diastolik;
    pasien->detak_jantung = detak_jantung;
    pasien->saturasi_oksigen = saturasi_oksigen;
    pasien->kadar_gula_darah = kadar_gula;
    pasien->berat_badan = berat_badan;
    pasien->tinggi_badan = tinggi_badan;
    pasien->kadar_kolesterol = kadar_kolesterol;
    pasien->trombosit = trombosit;

    printf("\nBerikut adalah daftar dokter yang tersedia:\n");
    int pilihan_dokter = IDX_UNDEFF, count = 0;
    int ruangan_tersedia[100][2];
    for (int i = 0; i < d->baris; i++)
    {
        for (int j = 0; j < d->kolom; j++)
        {
            Ruangan *r = &d->grid[i][j];
            if (r->dokter != NULL)
            {
                printf("%d. Dr. %s - Ruangan %c%d (Antrian: %d orang) - Aura %d - Biaya %d\n", count + 1, r->dokter->data->username, 'A' + i, j + 1, r->pasien.size + r->antrian.size, r->dokter->aura, r->dokter->biaya);
                ruangan_tersedia[count][0] = i;
                ruangan_tersedia[count][1] = j;
                count++;
            }
        }
    }
    if (count == 0)
    {
        printf("Tidak ada dokter yang tersedia saat ini.\n");
        return;
    }
    do
    {
        printf("Pilih dokter (1-%d): ", count);
        scanf("%d", &pilihan_dokter);
    } while (pilihan_dokter < 1 || pilihan_dokter > count);
    clearInputBuffer();

    int row = ruangan_tersedia[pilihan_dokter - 1][0];
    int col = ruangan_tersedia[pilihan_dokter - 1][1];
    Ruangan *ruangan = &d->grid[row][col];

    if (current_user->banarich < ruangan->dokter->biaya)
    {
        printf("\nMaaf Banarich kamu tidak cukup!\n");
        printf("Silakan pilih dokter lain atau mainkan mesin gacha!\n");
        return;
    }

    if (ruangan->pasien.size < d->kapasitas_ruangan)
    {
        enqueue(&ruangan->pasien, pasien->data->id);
        pasien->status_checkup = TRUE;

        // Menangani proses pembayaran
        pembayaranCheckup(ruangan->dokter, manager, current_user);

        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda langsung masuk ke dalam ruangan Dr. %s di ruangan %c%d.\n", ruangan->dokter->data->username, 'A' + row, col + 1);
        printf("Posisi antrian Anda: %d\n", ruangan->pasien.size);
    }
    else
    {
        if (ruangan->antrian.size >= d->kapasitas_antrian)
        {
            printf("Antrian luar ruangan pada dokter ini sudah penuh. Silakan pilih dokter lain.\n");
            return;
        }
        enqueue(&ruangan->antrian, pasien->data->id);
        pasien->status_checkup = TRUE;

        // Menangani proses pembayaran
        pembayaranCheckup(ruangan->dokter, manager, current_user);

        int posisi_total = ruangan->pasien.size + ruangan->antrian.size;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda terdaftar pada antrian luar ruangan Dr. %s di ruangan %c%d.\n", ruangan->dokter->data->username, 'A' + row, col + 1);
        printf("Posisi antrian Anda: %d\n", posisi_total);
    }
}

/* *** Diagnosis Pasien oleh Dokter *** */

/* I.S. :
   - current_user adalah dokter yang sedang login
   - status_login = true
   - Database dokter, pasien, penyakit, dan denah telah dimuat dengan benar
   - Antrian pasien mungkin kosong atau berisi
*/
/* F.S. :
   - Jika antrian tidak kosong:
       - Pasien terdepan di antrian diproses
       - Sistem mencocokkan gejala dengan database penyakit
       - Diagnosis disimpan dalam data pasien
   - Jika antrian kosong: tidak ada perubahan, hanya menampilkan pesan
*/
/* Proses : Dokter memanggil pasien dari antrian dan menentukan diagnosis berdasarkan gejala pasien */
void diagnosisPasien(Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePasien *db_pasien, DatabasePenyakit *db_penyakit, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "dokter"))
    {
        return;
    }

    int indeks_dokter = searchDokterById(db_dokter, current_user->id);

    if (indeks_dokter == IDX_UNDEFF)
    {
        printf("Data dokter dengan ID %d tidak ditemukan.\n", current_user->id);
        return;
    }

    Dokter *current_dokter = &db_dokter->dokter[indeks_dokter];
    int ruangan_dokter = current_dokter->ruang;
    int row_ruangan_dokter = ruangan_dokter / denah_rs->kolom;
    int col_ruangan_dokter = ruangan_dokter % denah_rs->kolom;

    Ruangan *current_room = &denah_rs->grid[row_ruangan_dokter][col_ruangan_dokter];
    if (isQueueEmpty(&current_room->pasien))
    {
        printf("Tidak ada pasien yang sedang diobati di ruangan ini.\n");
        printf("Kembali ke menu utama\n");
        return;
    }

    int id_pasien = current_room->pasien.idx_head->infoint;
    int indeks_pasien = searchPasienById(db_pasien, id_pasien);
    Pasien *pasien = &db_pasien->pasien[indeks_pasien];

    if (strlen(pasien->riwayat_penyakit) != 0)
    {
        if (pasien->inventory.jumlah == 0)
        {
            printf("Anda sudah mendiagnosis pasien %s! Silakan proses ke tahap selanjutnya dengan mengobati pasien %s.\n", pasien->data->username, pasien->data->username);
        }
        else
        {
            printf("Anda sudah mendiagnosis dan mengobati pasien %s! Tunggu hingga pasien %s pulang untuk mendiagnosis pasien selanjutnya.\n", pasien->data->username, pasien->data->username);
        }
        return;
    }

    // 3. Memulai diagnosis
    printf("Nama Pasien : %s\n", pasien->data->username);
    printf("Memulai proses diagnosis untuk pasien: %s (ID: %d)\n", pasien->data->username, pasien->data->id);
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
    for (int i = 0; i < db_penyakit->jumlah; i++)
    {
        Penyakit penyakit = db_penyakit->data[i];
        boolean kondisi_cocok = TRUE;

        if (!(pasien->suhu_tubuh >= penyakit.suhu_tubuh_min && pasien->suhu_tubuh <= penyakit.suhu_tubuh_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !(pasien->tekanan_darah_sistolik >= penyakit.tekanan_darah_sistolik_min && pasien->tekanan_darah_sistolik <= penyakit.tekanan_darah_sistolik_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !(pasien->tekanan_darah_diastolik >= penyakit.tekanan_darah_diastolik_min && pasien->tekanan_darah_diastolik <= penyakit.tekanan_darah_diastolik_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !(pasien->detak_jantung >= penyakit.detak_jantung_min && pasien->detak_jantung <= penyakit.detak_jantung_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !(pasien->saturasi_oksigen >= penyakit.saturasi_oksigen_min && pasien->saturasi_oksigen <= penyakit.saturasi_oksigen_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !((float)pasien->kadar_gula_darah >= penyakit.kadar_gula_darah_min && (float)pasien->kadar_gula_darah <= penyakit.kadar_gula_darah_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !(pasien->berat_badan >= penyakit.berat_badan_min && pasien->berat_badan <= penyakit.berat_badan_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !(pasien->tinggi_badan >= penyakit.tinggi_badan_min && pasien->tinggi_badan <= penyakit.tinggi_badan_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !(pasien->kadar_kolesterol >= penyakit.kadar_kolesterol_min && pasien->kadar_kolesterol <= penyakit.kadar_kolesterol_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok && !(pasien->trombosit >= penyakit.trombosit_min && pasien->trombosit <= penyakit.trombosit_max))
        {
            kondisi_cocok = FALSE;
        }
        if (kondisi_cocok)
        {
            strncpy(pasien->riwayat_penyakit, penyakit.nama_penyakit, sizeof(pasien->riwayat_penyakit) - 1);
            pasien->riwayat_penyakit[sizeof(pasien->riwayat_penyakit) - 1] = '\0';

            printf("Pasien %s (ID: %d) terdiagnosis %s!\n", pasien->data->username, pasien->data->id, penyakit.nama_penyakit);
            terdiagnosis = TRUE;
            break;
        }
    }
    if (!terdiagnosis)
    {
        // Bebaslan data pasien
        printf("Pasien %s (ID: %d) tidak terdiagnosis penyakit apapun.\n", pasien->data->username, pasien->data->id);
        strncpy(pasien->riwayat_penyakit, "Tidak terdiagnosis", sizeof(pasien->riwayat_penyakit) - 1);
        pasien->berat_badan = 0;
        pasien->suhu_tubuh = 0;
        pasien->tekanan_darah_sistolik = 0;
        pasien->tekanan_darah_diastolik = 0;
        pasien->detak_jantung = 0;
        pasien->saturasi_oksigen = 0;
        pasien->kadar_gula_darah = 0;
        pasien->tinggi_badan = 0;
        pasien->kadar_kolesterol = 0;
        pasien->trombosit = 0;
        pasien->status_checkup = FALSE;
        freeStack(&pasien->perut);
        freeRiwayatPenyakit(pasien);

        // Atur ulang antrian
        dequeue(&denah_rs->grid[row_ruangan_dokter][col_ruangan_dokter].pasien);
        if (!isQueueEmpty(&denah_rs->grid[row_ruangan_dokter][col_ruangan_dokter].antrian))
        {
            int id_pasien_masuk = dequeue(&denah_rs->grid[row_ruangan_dokter][col_ruangan_dokter].antrian);
            enqueue(&denah_rs->grid[row_ruangan_dokter][col_ruangan_dokter].pasien, id_pasien_masuk);
        }

        printf("Selamat! Anda sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
        nimonsLove();
        return;
    }
}
