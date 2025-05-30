#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void tambahDokter(DatabasePengguna *db_pengguna, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");
    char username[MAX_CAPACITY];
    char password[MAX_CAPACITY];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    int found = caseInsensitiveChecker(&db_pengguna, username);
    if (found != IDX_UNDEFF)
    {
        printf("Mohon maaf, Anda tidak dapat menambahkan Dokter dengan username %s karena username telah digunakan!\n", username);
    }
    else
    {
        Pengguna p;
        memset(&p, 0, sizeof(Pengguna));
        p.id = lastIdxUser(db_pengguna) + 1;
        strcpy(p.username, username);
        strcpy(p.password, password);
        strcpy(p.role, "dokter");
        adb_dokterNewUser(db_pengguna, p);

        adb_dokterNewDokter(db_dokter, p);
        printf("\nDokter %s berhasil ditambahkan!\n", username);
    }
}

char *dokterDiRuangan(Denah *d, int row, int col)
{
    return d->grid[row][col].dokter->data->username;
}

boolean isRuanganKosong(Denah *d, int row, int col)
{
    return (d->grid[row][col].dokter == NULL);
}

boolean isRuanganDitempatiDokterLain(Denah *d, int row, int col, const char *username)
{
    if (d->grid[row][col].dokter == NULL)
    {
        return FALSE;
    }
    return (strcmp(d->grid[row][col].dokter->data->username, username) != 0);
}

void assignDokter(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");

    char username[MAX_CAPACITY];
    char ruanganStr[10];

    printf("Username: ");
    scanf("%s", username);
    printf("Ruangan : ");
    scanf("%s", ruanganStr);

    printf("\n");

    int row = ruanganStr[0] - 'A';
    int col = atoi(&ruanganStr[1]) - 1;

    if (row < 0 || row >= d->baris || col < 0 || col >= d->kolom)
    {
        printf("Ruangan tidak valid!\n");
        return;
    }

    int indeks_dokter = searchDokterByUsername(db_dokter, username);
    if (indeks_dokter == IDX_UNDEFF)
    {
        printf("Tidak ada dokter dengan username %s!\n", username);
        return;
    }

    if (ruanganDokter(db_dokter, indeks_dokter) != IDX_UNDEFF)
    {
        printf("Dokter %s sudah menempati ruangan %s!\n", username, ruanganDokterStr(d, db_dokter, indeks_dokter));
        if (isRuanganDitempatiDokterLain(d, row, col, username))
        {
            printf("Ruangan %s juga sudah ditempati dokter %s!\n", ruanganStr, dokterDiRuangan(d, row, col));
        }
    }
    else
    {
        if (!isRuanganKosong(d, row, col))
        {
            printf("Dokter %s sudah menempati ruangan %s!\n", dokterDiRuangan(d, row, col), ruanganStr);
            printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
        }
        else
        {
            d->grid[row][col].dokter = &db_dokter->dokter[indeks_dokter];
            db_dokter->dokter[indeks_dokter].ruang = row * d->kolom + col;
            printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, ruanganStr);
        }
    }
}

void ngobatin(Pengguna *current_user, Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, MapObatPenyakit *m, boolean *status_login)
{
    validasiAkses(current_user, status_login, "dokter");

    int indeks_dokter = searchDokterById(db_dokter, current_user->id);

    if (indeks_dokter == IDX_UNDEFF)
    {
        printf("Dokter dengan ID %d tidak ditemukan.\n", current_user->id);
        return;
    }

    Dokter *current_dokter = &db_dokter->dokter[indeks_dokter];
    int ruangan_dokter = current_dokter->ruang;
    int row_ruangan_dokter = ruangan_dokter / denah_rs->kolom;
    int col_ruangan_dokter = ruangan_dokter % denah_rs->kolom;

    if (ruangan_dokter == IDX_UNDEFF)
    {
        printf("Dokter tidak berada di ruangan manapun.\n");
        printf("Kembali ke menu utama\n");
        return;
    }

    Ruangan *current_room = &denah_rs->grid[row_ruangan_dokter][col_ruangan_dokter];

    if (isQueueEmpty(&current_room->pasien))
    {
        printf("Tidak ada pasien yang sedang diobati di ruangan ini.\n");
        printf("Kembali ke menu utama\n");
        return;
    }

    int id_pasien = current_room->pasien.idxHead->infoint;
    int indeks_pasien = searchPasienById(db_pasien, id_pasien);
    if (indeks_pasien == IDX_UNDEFF)
    {
        printf("Pasien dengan ID %d tidak ditemukan.\n", current_user->id);
        return;
    }

    Pasien *pasien = &db_pasien->pasien[indeks_pasien];

    if (strlen(pasien->riwayat_penyakit) == 0)
    {
        printf("Anda belum mendiagnosis pasien %s!\n", pasien->data->username);
        return;
    }

    if (pasien->inventory.jumlah != 0)
    {
        printf("Anda sudah mengobati pasien %s! Tunggu hingga pasien %s pulang untuk mengobati pasien selanjutnya.\n", pasien->data->username, pasien->data->username);
        return;
    }

    printf("Dokter sedang mengobati pasien!\n\n");
    printf("Nama Pasien : %s\n", pasien->data->username);
    int indeks_penyakit = searchPenyakitByNama(db_penyakit, pasien->riwayat_penyakit);
    if (indeks_penyakit == IDX_UNDEFF)
    {
        printf("Penyakit %s tidak ditemukan!\n", pasien->riwayat_penyakit);
    }

    char namaPenyakit[100];
    strcpy(namaPenyakit, db_penyakit->data[indeks_penyakit].nama_penyakit);
    int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, db_penyakit->data[indeks_penyakit].id_penyakit);
    if (indeks_penyakit_map == IDX_UNDEFF)
    {
        printf("Obat untuk penyakit %s dengan ID %d tidak ditemukan di database.\n", db_penyakit->data[indeks_penyakit].nama_penyakit, db_penyakit->data[indeks_penyakit].id_penyakit);
    }
    else
    {
        printf("Pasien memiliki penyakit %s\n", namaPenyakit);
        printf("Obat yang harus diberikan:\n");
        for (int j = 0; j < m->data[indeks_penyakit_map].list_obat.jumlah; j++)
        {
            printf("%d. %s\n", j + 1, m->data[indeks_penyakit_map].list_obat.data[j].nama);
        }
        pasien->inventory = m->data[indeks_penyakit_map].list_obat;
    }
}

void diagnosisPasien(Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePasien *db_pasien, DatabasePenyakit *db_penggunaP, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "dokter");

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

    Ruangan *currentRoom = &denah_rs->grid[row_ruangan_dokter][col_ruangan_dokter];
    if (isQueueEmpty(&currentRoom->pasien))
    {
        printf("Tidak ada pasien yang sedang diobati di ruangan ini.\n");
        printf("Kembali ke menu utama\n");
        return;
    }

    int patientId = currentRoom->pasien.idxHead->infoint;
    int indeks_pasien = searchPasienById(db_pasien, patientId);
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
    for (int i = 0; i < db_penggunaP->jumlah; i++)
    {
        Penyakit penyakit = db_penggunaP->data[i];
        boolean kondisiCocok = TRUE;

        if (!(pasien->suhu_tubuh >= penyakit.suhu_tubuh_min && pasien->suhu_tubuh <= penyakit.suhu_tubuh_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->tekanan_darah_sistolik >= penyakit.tekanan_darah_sistolik_min && pasien->tekanan_darah_sistolik <= penyakit.tekanan_darah_sistolik_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->tekanan_darah_diastolik >= penyakit.tekanan_darah_diastolik_min && pasien->tekanan_darah_diastolik <= penyakit.tekanan_darah_diastolik_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->detak_jantung >= penyakit.detak_jantung_min && pasien->detak_jantung <= penyakit.detak_jantung_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->saturasi_oksigen >= penyakit.saturasi_oksigen_min && pasien->saturasi_oksigen <= penyakit.saturasi_oksigen_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !((float)pasien->kadar_gula_darah >= penyakit.kadar_gula_darah_min && (float)pasien->kadar_gula_darah <= penyakit.kadar_gula_darah_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->berat_badan >= penyakit.berat_badan_min && pasien->berat_badan <= penyakit.berat_badan_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->tinggi_badan >= penyakit.tinggi_badan_min && pasien->tinggi_badan <= penyakit.tinggi_badan_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->kadar_kolesterol >= penyakit.kadar_kolesterol_min && pasien->kadar_kolesterol <= penyakit.kadar_kolesterol_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok && !(pasien->trombosit >= penyakit.trombosit_min && pasien->trombosit <= penyakit.trombosit_max))
        {
            kondisiCocok = FALSE;
        }
        if (kondisiCocok)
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
        printf("Pasien %s (ID: %d) tidak terdiagnosis penyakit apapun.\n", pasien->data->username, pasien->data->id);
        strncpy(pasien->riwayat_penyakit, "Tidak terdiagnosis", sizeof(pasien->riwayat_penyakit) - 1);
        pasien->riwayat_penyakit[sizeof(pasien->riwayat_penyakit) - 1] = '\0';
        freeStack(&pasien->perut);
        dequeue(&denah_rs->grid[row_ruangan_dokter][col_ruangan_dokter].pasien);
        printf("Selamat! Anda sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
        nimonsLove();
        return;
    }
}