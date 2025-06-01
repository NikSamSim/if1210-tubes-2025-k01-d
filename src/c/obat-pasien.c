/* File : obat_pasien.c
 * Deskripsi : Modul yang mengelola interaksi pasien dengan obat,
 *             termasuk minum obat, minum penawar, dan pulang dari dokter.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* *** Prosedur pengobatan pasien *** */

/* I.S. :
   - current_user adalah dokter yang sedang login
   - status_login = true
   - Dokter sudah berada dalam ruangan dengan antrian pasien
   - Pasien terdepan dalam antrian sudah memiliki riwayat_penyakit (sudah didiagnosis)
   - Pasien belum memiliki inventory obat
   - Database dokter, pasien, penyakit, dan denah telah dimuat
   - Map relasi penyakit-obat telah tersedia
*/
/* F.S. :
   - Jika penyakit ditemukan dan memiliki daftar obat: pasien menerima daftar obat tersebut di inventory
   - Jika penyakit tidak ditemukan atau tidak memiliki obat: ditampilkan pesan kesalahan
   - Jika pasien sudah pernah diobati: tidak dilakukan perubahan, hanya ditampilkan pesan
*/
/* Proses : Dokter memberikan obat kepada pasien berdasarkan penyakit yang telah didiagnosis */
void ngobatin(Pengguna *current_user, Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, MapObatPenyakit *m, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "dokter"))
    {
        return;
    }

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

    int id_pasien = current_room->pasien.idx_head->infoint;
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
        copyListObat(m->data[indeks_penyakit_map].list_obat, &pasien->inventory);
        for (int j = 0; j < pasien->inventory.jumlah; j++)
        {
            printf("%d. %s\n", j + 1, pasien->inventory.data[j].nama);
        }
    }
}

/* Helper */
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

/* *** Prosedur pasien minum obat dari inventory *** */

/*          Jika nyawa pasien habis, pasien dihapus dari rumah sakit dan logout otomatis.
 * I.S.    current_user sudah login sebagai pasien, data pasien ada di db_pasien.
 * F.S.    Obat yang diminum dihapus dari inventory dan dimasukkan ke dalam stack perut.
 *         Nyawa pasien terupdate, pasien bisa dihapus jika nyawa habis.
 * Proses : Pasien memilih obat dari inventory dan meminumnya. Jika salah obat, nyawa berkurang.
 * */
void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePengguna *db_pengguna, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

    int idx = searchPasienByUsername(db_pasien, current_user->username);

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

    int x;
    // Loop hingga masukan benar
    do
    {
        printf("\nPilih obat untuk diminum (-1 untuk batal): ");
        scanf("%d", &x);
        if (x == IDX_UNDEFF)
        {
            printf("Aksi minum obat dibatalkan!\n");
            return;
        }
    } while (x < 0 || x > inventory->jumlah);
    x--;

    // Jika pilihan obat benar
    Obat obat_diminum = current_pasien->inventory.data[x];

    push(perut, obat_diminum);
    printf("\nGLEKGLEKGLEK... ");
    printf("Obat %s\n", inventory->data[x].nama);
    printf("berhasil diminum!!!\n");
    Obat obat_dihapus;
    deleteAtListObat(inventory, &obat_dihapus, x);

    int indeks_penyakit = searchPenyakitByNama(db_penyakit, current_pasien->riwayat_penyakit);
    if (indeks_penyakit == IDX_UNDEFF)
    {
        printf("Penyakit %s tidak ditemukan.\n", current_pasien->riwayat_penyakit);
    }

    int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, db_penyakit->data[indeks_penyakit].id_penyakit);
    if (indeks_penyakit_map == IDX_UNDEFF)
    {
        printf("Obat untuk penyakit %s tidak ditemukan.\n", current_pasien->riwayat_penyakit);
    }

    ListObat list_obat_dokter;
    createListObat(&list_obat_dokter);
    copyListObat(m->data[indeks_penyakit_map].list_obat, &list_obat_dokter);

    int indeks_obat_diperut = lengthStack(&current_pasien->perut) - 1;

    // Penyakit dan obatnya pasti ditemukan
    if (obat_dihapus.id != list_obat_dokter.data[indeks_obat_diperut].id)
    {
        printf("\nGawat! Anda salah minum obat!\n");
        current_pasien->nyawa--;
        printf("Sisa nyawa: ");
        printNyawa(current_pasien->nyawa);
    }

    if (current_pasien->nyawa == 0)
    {
        deletePasien(denah_rs, db_pengguna, db_pasien, current_pasien, idx);
        printf("Nyawa habis! Anda dikeluarkan dari rumah sakit.\n");
        logout(status_login, current_user);
    }
    clearInputBuffer();
}

/* *** Prosedur pasien minum penawar untuk mengeluarkan obat dari perut *** */

/* I.S.    current_user sudah login sebagai pasien, data pasien ada di db_pasien, dan perut tidak kosong.
 * F.S.    Obat terakhir dikeluarkan dari stack perut dan dimasukkan ke inventory pasien.
 *         Nyawa pasien bertambah maksimal 3.
 * Proses : Mengeluarkan obat terakhir yang diminum dari perut pasien dan memasukkannya kembali ke inventory,
 *          serta menambah nyawa pasien jika masih kurang dari maksimum (3). */
void minumPenawar(DatabasePasien *db_pasien, DatabasePenyakit *db_penyakit, MapObatPenyakit *m, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

    int idx = searchPasienByUsername(db_pasien, current_user->username);

    if (idx == IDX_UNDEFF)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }
    Pasien *current_pasien = &db_pasien->pasien[idx];
    ListObat *inventory = &current_pasien->inventory;
    Stack *perut = &current_pasien->perut;

    if (isStackEmpty(perut))
    {
        printf("Perut kosong!! Belum ada obat yang dimakan\n");
    }
    else
    {
        int indeks_obat_diperut = lengthStack(&current_pasien->perut) - 1;

        // Mengeluarkan dari perut dan mengembalikan obat ke inventory
        Obat obat_dikeluarkan;
        pop(perut, &obat_dikeluarkan);
        insertLastListObat(inventory, obat_dikeluarkan);
        printf("Uwekkk!!! ");
        printf("Obat %s\n", obat_dikeluarkan.nama);
        printf("keluar dan kembali ke inventory\n");

        // Cek apakah obat yang dikeluarkan sudah pada urutan minum yang benar
        int indeks_penyakit = searchPenyakitByNama(db_penyakit, current_pasien->riwayat_penyakit);
        if (indeks_penyakit == IDX_UNDEFF)
        {
            printf("Penyakit %s tidak ditemukan.\n", current_pasien->riwayat_penyakit);
        }

        int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, db_penyakit->data[indeks_penyakit].id_penyakit);
        if (indeks_penyakit_map == IDX_UNDEFF)
        {
            printf("Obat untuk penyakit %s tidak ditemukan.\n", current_pasien->riwayat_penyakit);
        }

        ListObat list_obat_dokter;
        createListObat(&list_obat_dokter);
        copyListObat(m->data[indeks_penyakit_map].list_obat, &list_obat_dokter);

        if (obat_dikeluarkan.id != list_obat_dokter.data[indeks_obat_diperut].id)
        {
            if (current_pasien->nyawa < 3)
            {
                current_pasien->nyawa++;
            }
        }
        else
        {
            printf("Obat yang dikeluarkan sudah diminum pada urutan yang benar! Nyawa tidak bertambah.\n");
        }
        printf("Sisa nyawa: ");
        printNyawa(current_pasien->nyawa);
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
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

    int indeks_pasien = searchPasienByUsername(db_pasien, current_user->username);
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
        // Mengatur ulang informasi pasien
        current_pasien->suhu_tubuh = 0;
        current_pasien->tekanan_darah_sistolik = 0;
        current_pasien->tekanan_darah_diastolik = 0;
        current_pasien->detak_jantung = 0;
        current_pasien->saturasi_oksigen = 0;
        current_pasien->kadar_gula_darah = 0;
        current_pasien->tinggi_badan = 0;
        current_pasien->kadar_kolesterol = 0;
        current_pasien->trombosit = 0;
        current_pasien->status_checkup = 0;
        freeStack(&current_pasien->perut);
        freeRiwayatPenyakit(current_pasien);

        // Menentukan row dan col ruangan
        int row = idx_ruangan_pasien / d->kolom;
        int col = idx_ruangan_pasien % d->kolom;

        // Menambahkan aura dokter
        d->grid[row][col].dokter->aura++;

        // Mengatur ulang antrian
        dequeue(&d->grid[row][col].pasien);
        if (!isQueueEmpty(&d->grid[row][col].antrian))
        {
            int id_pasien_masuk = dequeue(&d->grid[row][col].antrian);
            enqueue(&d->grid[row][col].pasien, id_pasien_masuk);
        }

        printf("Selamat! Anda sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
        nimonsLove();
        return;
    }

    printf("Maaf, tapi kamu masih belum bisa pulang!\n");
    printf("\nUrutan peminuman obat yang diharapkan:\n");
    for (int i = 0; i < list_obat_dokter->jumlah; i++)
    {
        printf("%d. %s\n", i + 1, list_obat_dokter->data[i].nama);
    }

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
