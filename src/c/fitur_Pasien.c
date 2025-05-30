/* File : fitur_Pasien.c */
/* Berisi fungsi-fungsi yang menangani pemeriksaan, pengobatan, dan kepulangan pasien */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* *** Menampilkan indikator nyawa pasien *** */

/* I.S.    nyawa >= 0 dan <= 3
 * F.S.    Indikator nyawa tercetak di layar.
 * Proses : Menampilkan visual indikator nyawa pasien dengan simbol lingkaran merah (nyawa) dan hitam (kehilangan nyawa). */
void printNyawa(int nyawa)
{
    for (int i = 0; i < 3; i++)
    {
        if (i < nyawa)
            printf("🔴");
        else
            printf("⚫");
    }
    printf("\n");
}

/*
I.S.  current_user sudah login dengan status_login = true
F.S.  Menampilkan posisi antrian atau pesan jika pasien tidak terdaftar dalam antrian.
Proses : Menampilkan posisi pasien pada antrian check-up dokter yang sedang berjalan.
*/
void antrianSaya(Denah denah_rs, DatabasePasien db_pengguna_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int indeks_pasien = searchPasienById(&db_pengguna_pasien, current_user->id);
    if (indeks_pasien == IDX_UNDEFF)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
    }

    Pasien saya = db_pengguna_pasien.pasien[indeks_pasien];
    int ruangan_saya_inside;
    int posisi_saya_inside;
    searchPasienInRuangan(denah_rs, &db_pengguna_pasien, &saya, &ruangan_saya_inside, &posisi_saya_inside);

    if (ruangan_saya_inside != IDX_UNDEFF)
    {
        printf("Anda sedang berada di dalam ruangan dokter!\n");
    }
    else
    {
        int ruangan_saya_outside;
        int posisi_saya_outside;
        searchPasienInAntrian(denah_rs, &db_pengguna_pasien, &saya, &ruangan_saya_outside, &posisi_saya_outside);
        if (ruangan_saya_outside == IDX_UNDEFF)
        {
            printf("Anda belum terdaftar dalam antrian check-up!\n");
        }
        else
        {
            int row = ruangan_saya_outside / denah_rs.kolom;
            int col = ruangan_saya_outside % denah_rs.kolom;
            static char ruanganStr[20];
            printf("\nStatus antrian Anda:\n");
            printf("Dokter: %s\n", denah_rs.grid[row][col].dokter->data->username);
            sprintf(ruanganStr, "%c%d", 'A' + row, col + 1);
            printf("Ruangan: %s\n", ruanganStr);
            printf("Posisi antrian: %d dari %d\n", posisi_saya_outside, denah_rs.grid[row][col].antrian.size);
        }
    }
};

/* *** Prosedur pasien minum obat dari inventory *** */

/*          Jika nyawa pasien habis, pasien dihapus dari rumah sakit dan logout otomatis.
 * I.S.    current_user sudah login sebagai pasien, data pasien ada di db_pasien.
 * F.S.    Obat yang diminum dihapus dari inventory dan dimasukkan ke dalam stack perut.
 *         Nyawa pasien terupdate, pasien bisa dihapus jika nyawa habis.
 * Proses : Pasien memilih obat dari inventory dan meminumnya. Jika salah obat, nyawa berkurang.
 * */
void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePengguna *db_pengguna, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int idx = searchPasien(db_pasien, current_user->username);

    if (idx == IDX_UNDEFF)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }

    Pasien *current_pasien = &db_pasien->pasien[idx];
    if (db_pasien->pasien[idx].nyawa <= 0)
    {
        deletePasien(denah_rs, db_pengguna, db_pasien, current_pasien, idx);
        return;
    }

    ListObat *inventory = &current_pasien->inventory;
    Stack *perut = &current_pasien->perut;

    if (strlen(current_pasien->riwayat_penyakit) == 0)
    {
        printf("\nAnda belum terdiagnosis penyakit apapun!\n");
        return;
    }

    if (inventory->jumlah == 0)
    {
        printf("Inventory kosong! Tidak ada obat untuk diminum.\n");
        return;
    }

    printf("\n============ DAFTAR OBAT ============\n");
    for (int i = 0; i < inventory->jumlah; i++)
    {
        printf("%d. %s\n", i + 1, inventory->data[i].nama);
    }

    printf("Pilih obat untuk diminum: ");
    int x;
    scanf("%d", &x);
    x--;

    if (x < 0 || x > inventory->jumlah - 1)
    {
        printf("Masukan tidak valid!\n");
        clearInputBuffer();
        return;
    }

    // Jika pilihan obat benar
    if (x >= 0 && x < inventory->jumlah)
    {
        Obat obat_diminum = current_pasien->inventory.data[x];
        printf("%s\n", obat_diminum.nama);

        push(perut, obat_diminum);
        printf("\nGLEKGLEKGLEK... ");
        printf("Obat %s\n", inventory->data[x].nama);
        printf("berhasil diminum!!!\n");
        Obat obat_dihapus;
        deleteAtListObat(inventory, &obat_dihapus, x);

        int indeks_penyakit = searchPenyakitByNama(db_penyakit, current_pasien->riwayat_penyakit);
        int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, db_penyakit->data[indeks_penyakit].id_penyakit);
        ListObat *list_obat_dokter = &m->data[indeks_penyakit_map].list_obat;

        int indeks_obat_diperut = lengthStack(&current_pasien->perut) - 1;

        // Penyakit dan obatnya pasti ditemukan
        if (obat_dihapus.id != list_obat_dokter->data[indeks_obat_diperut].id)
        {
            printf("\nGawat! Anda salah minum obat!\n");
            current_pasien->nyawa--;
            printf("Sisa nyawa: ");
            printNyawa(current_pasien->nyawa);
        }

        if (current_pasien->nyawa == 0)
        {
            deletePasien(denah_rs, db_pengguna, db_pasien, current_pasien, idx);
            logout(status_login, current_user);
            printf("Nyawa habis! Anda dikeluarkan dari rumah sakit.\n");
        }
        clearInputBuffer();
    }
    else
    {
        printf("Pilihan nomor tidak tersedia!\n");
    }
}

/* *** Prosedur pasien minum penawar untuk mengeluarkan obat dari perut *** */

/* I.S.    current_user sudah login sebagai pasien, data pasien ada di db_pasien, dan perut tidak kosong.
 * F.S.    Obat terakhir dikeluarkan dari stack perut dan dimasukkan ke inventory pasien.
 *         Nyawa pasien bertambah maksimal 3.
 * Proses : Mengeluarkan obat terakhir yang diminum dari perut pasien dan memasukkannya kembali ke inventory,
 *          serta menambah nyawa pasien jika masih kurang dari maksimum (3). */
void minumPenawar(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int idx = searchPasien(db_pasien, current_user->username);

    if (idx == IDX_UNDEFF)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }
    Pasien *pasien = &db_pasien->pasien[idx];
    ListObat *inventory = &pasien->inventory;
    Stack *perut = &pasien->perut;

    if (isStackEmpty(perut))
    {
        printf("Perut kosong!! Belum ada obat yang dimakan\n");
    }
    else
    {
        Obat obat;
        pop(perut, &obat);
        insertLastListObat(inventory, &obat);
        printf("Uwekkk!!! ");
        printf("Obat %s\n", obat.nama);
        printf("keluar dan kembali ke inventory\n");

        if (pasien->nyawa < 3)
        {
            pasien->nyawa++;
        }

        printf("Sisa nyawa: ");
        printNyawa(pasien->nyawa);
    }
}

/* *** Prosedur pasien melakukan proses pulang dari dokter *** */

/* I.S.    current_user sudah login sebagai pasien, data pasien ada di db_pasien.
 * F.S.    Jika sembuh, pasien keluar dari antrian dokter.
 *         Jika belum sembuh, pasien diberi informasi urutan obat yang harus diminum.
 * Proses : Memeriksa kondisi pasien dan obat yang sudah diminum. Jika pasien sembuh,
 *          pasien keluar dari antrian dan dapat pulang. Jika belum sembuh, diberikan informasi obat yang harus diminum. */
void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int indeks_pasien = searchPasien(db_pasien, current_user->username);
    if (indeks_pasien == IDX_UNDEFF)
    {
        printf("Data pasien pengguna tidak ditemukan!\n");
        return;
    }

    Pasien *current_pasien = &db_pasien->pasien[indeks_pasien];

    int idx_ruangan_pasien = indeksRuanganPasien(d, current_pasien);
    if (idx_ruangan_pasien == IDX_UNDEFF)
    {
        printf("\nAnda bukan pasien terdepan dalam antrian! Anda tidak memiliki akses terhadap fitur ini.\n");
        return;
    }

    if ((strlen(current_pasien->riwayat_penyakit) == 0) || (lengthStack(&current_pasien->perut) == 0 && current_pasien->inventory.jumlah == 0))
    {
        printf("\nKamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    printf("\nDokter sedang memeriksa keadaanmu... \n\n");

    if (current_pasien->inventory.jumlah > 0)
    {
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        return;
    }

    int indeks_penyakit = searchPenyakitByNama(db_penyakit, current_pasien->riwayat_penyakit);
    int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, db_penyakit->data[indeks_penyakit].id_penyakit);

    ListObat *list_obat_dokter = &m->data[indeks_penyakit_map].list_obat;
    int length = lengthStack(&current_pasien->perut);

    ListObat list_minum;
    createListObat(&list_minum);
    stacktoList(&current_pasien->perut, &list_minum);

    if (current_pasien->nyawa == 3 && length > 0)
    {
        freeStack(&current_pasien->perut);
        int row = idx_ruangan_pasien / d->kolom;
        int col = idx_ruangan_pasien % d->kolom;
        d->grid[row][col].dokter->aura++;
        dequeue(&d->grid[row][col].pasien);
        printf("Selamat! Anda sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
        nimonsLove();
        return;
    }

    printf("Maaf, tapi kamu masih belum bisa pulang!\n");
    printf("\nUrutan peminuman obat yang diharapkan:\n");
    printListObat(list_obat_dokter);

    printf("\nUrutan obat yang kamu minum:\n");
    if (isStackEmpty(&current_pasien->perut))
    {
        printf("-");
    }
    else
    {
        for (int i = 0; i < list_minum.jumlah; i++)
        {
            printf("%d. %s\n", i + 1, list_minum.data[i].nama);
        }
    }

    printf("\n\nSilahkan kunjungi dokter untuk meminta penawar yang sesuai !\n");
}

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
void daftarCheckup(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int idx_pasien = searchPasien(db_pasien, current_user->username);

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

    if (pasien->status_checkup == 1)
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
                printf("%d. Dr. %s - Ruangan %c%d (Antrian: %d orang) - Aura %d\n", count + 1, r->dokter->data->username, 'A' + i, j + 1, r->pasien.size + r->antrian.size, r->dokter->aura);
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

    int row = ruangan_tersedia[pilihan_dokter - 1][0];
    int col = ruangan_tersedia[pilihan_dokter - 1][1];
    Ruangan *ruangan = &d->grid[row][col];

    if (ruangan->pasien.size < d->kapasitas_ruangan)
    {
        enqueue(&ruangan->pasien, pasien->data->id);
        pasien->status_checkup = 1;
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
        pasien->status_checkup = 1;
        int posisi_luar = 1;
        LinkedListInt *curr = ruangan->antrian.idxHead;
        while (curr != NULL)
        {
            if (curr->infoint == pasien->data->id)
                break;
            posisi_luar++;
            curr = curr->next;
        }
        int posisi_total = ruangan->pasien.size + posisi_luar;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda terdaftar pada antrian luar ruangan Dr. %s di ruangan %c%d.\n", ruangan->dokter->data->username, 'A' + row, col + 1);
        printf("Posisi antrian Anda: %d\n", posisi_total);
    }
}

/* I.S.  current_user sudah login dan pasien terdaftar dalam antrian luar ruangan
   F.S.  Posisi antrian pasien menjadi paling depan, atau pesan gagal jika tidak memungkinkan.
   Proses : Memindahkan pasien ke posisi depan antrian luar ruangan dokter. */
void skipAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int idx = searchPasien(db_pengguna_pasien, current_user->username);

    if (idx == IDX_UNDEFF)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }

    Pasien *current_pasien = &db_pengguna_pasien->pasien[idx];
    int ruangan_pasien_didalam;
    int posisi_padien_didalam;
    searchPasienInRuangan(*denah_rs, db_pengguna_pasien, current_pasien, &ruangan_pasien_didalam, &posisi_padien_didalam);

    int ruangan_antrian_pasien;
    int posisi_pasien;
    searchPasienInAntrian(*denah_rs, db_pengguna_pasien, current_pasien, &ruangan_antrian_pasien, &posisi_pasien);

    if (ruangan_pasien_didalam != IDX_UNDEFF)
    {
        printf("Anda sedang berada di dalam ruangan dokter!\n");
    }
    else if (ruangan_pasien_didalam == IDX_UNDEFF && ruangan_antrian_pasien == IDX_UNDEFF)
    {
        printf("Skip antrian gagal! Anda tidak sedang terdaftar dalam antrian manapun!\n");
    }
    else if (ruangan_antrian_pasien != IDX_UNDEFF)
    {
        if (posisi_pasien == 1)
        {
            printf("Anda sudah berada di posisi paling depan antrian! Tidak bisa skip lagi.\n");
        }
        else
        {
            int row = ruangan_antrian_pasien / denah_rs->kolom;
            int col = ruangan_antrian_pasien % denah_rs->kolom;
            moveFirst(&denah_rs->grid[row][col].antrian, current_pasien->data->id);
            int posisi_pasien_afterskip;
            searchPasienInAntrian(*denah_rs, db_pengguna_pasien, current_pasien, &ruangan_antrian_pasien, &posisi_pasien_afterskip);

            char ruanganStr[10];
            printf("Anda berhasil maju ke depan antrian %s di ruangan %s! \n", denah_rs->grid[row][col].dokter->data->username, ruanganStr);
            printf("Posisi antrian Anda sekarang: %d\n", posisi_pasien_afterskip);
        }
    }
}

/* I.S.  current_user sudah login dan pasien terdaftar dalam antrian luar ruangan
   F.S.  Pasien dihapus dari antrian, atau pesan gagal jika tidak terdaftar dalam antrian.
   Proses : Membatalkan pendaftaran pasien dalam antrian luar ruangan dokter. */
void cancelAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int idx = searchPasien(db_pengguna_pasien, current_user->username);

    if (idx == IDX_UNDEFF)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }

    Pasien *current_pasien = &db_pengguna_pasien->pasien[idx];
    int ruangan_pasien_didalam;
    int posisi_padien_didalam;
    searchPasienInRuangan(*denah_rs, db_pengguna_pasien, current_pasien, &ruangan_pasien_didalam, &posisi_padien_didalam);

    int ruangan_antrian_pasien;
    int posisi_pasien;
    searchPasienInAntrian(*denah_rs, db_pengguna_pasien, current_pasien, &ruangan_antrian_pasien, &posisi_pasien);

    if (ruangan_pasien_didalam != IDX_UNDEFF)
    {
        printf("Anda sedang berada di dalam ruangan dokter! Pembatalan antrian tidak dapat dilakukan.\n");
    }
    else if (ruangan_pasien_didalam == IDX_UNDEFF && ruangan_antrian_pasien == IDX_UNDEFF)
    {
        printf("Pembatalan antrian gagal! Anda tidak sedang terdaftar dalam antrian manapun!\n");
    }
    else
    {
        int row = ruangan_antrian_pasien / denah_rs->kolom;
        int col = ruangan_antrian_pasien % denah_rs->kolom;
        int indeks_pasien_dilist = posisi_pasien - 1;
        int id_pasien_dihapus;
        deleteAtLinkedListInt(&denah_rs->grid[row][col].antrian.idxHead, indeks_pasien_dilist, &id_pasien_dihapus);
        denah_rs->grid[row][col].antrian.size--;

        char ruanganStr[10];
        printf("Anda berhasil keluar dari antrian %s di ruangan %s! \n", denah_rs->grid[row][col].dokter->data->username, ruanganStr);
    }
}