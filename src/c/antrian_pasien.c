

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/*
I.S.  current_user sudah login dengan status_login = true
F.S.  Menampilkan posisi antrian atau pesan jika pasien tidak terdaftar dalam antrian.
Proses : Menampilkan posisi pasien pada antrian check-up dokter yang sedang berjalan.
*/
void antrianSaya(Denah denah_rs, DatabasePasien db_pengguna_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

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

/* I.S.  current_user sudah login dan pasien terdaftar dalam antrian luar ruangan
   F.S.  Posisi antrian pasien menjadi paling depan, atau pesan gagal jika tidak memungkinkan.
   Proses : Memindahkan pasien ke posisi depan antrian luar ruangan dokter. */
void skipAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

    int idx = searchPasienByUsername(db_pengguna_pasien, current_user->username);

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
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

    int idx = searchPasienByUsername(db_pengguna_pasien, current_user->username);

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
        deleteAtLinkedListInt(&denah_rs->grid[row][col].antrian.idx_head, indeks_pasien_dilist, &id_pasien_dihapus);
        denah_rs->grid[row][col].antrian.size--;

        char ruanganStr[10];
        printf("Anda berhasil keluar dari antrian %s di ruangan %s! \n", denah_rs->grid[row][col].dokter->data->username, ruanganStr);
    }
}