#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"
#include "adt.h"
#include "functioh.h"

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

void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePengguna *db_pengguna, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int idx = searchPasien(db_pasien, current_user->username);

    if (idx == -1)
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

void minumPenawar(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "pasien");

    int idx = searchPasien(db_pasien, current_user->username);

    if (idx == -1)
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