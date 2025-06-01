/* File: banarich.h
 * Deskripsi: Beerisi fitur-fitur terkait sistem Banarich, termasuk RNG untuk biaya dokter dan banarich awal,
 *            fitur ihat dompet untuk pasien dan dokter, lihat finansial rumah sakit untuk manager,
 *            serta fitur gacha untuk pasien.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

unsigned int seed = 4;
#define m 1210
#define a 12
#define c 10

/* Menghasilkan bilangan acak selanjutnya menggunakan algoritma Linear Congruential Generator (LCG).
 * I.S. Nilai seed terdefinisi.
 * F.S. Menghasilkan bilangan acak berikutnya, memperbarui nilai seed.
 */
unsigned int nextRandom()
{
    seed = ((a * seed) + c) % m;
    return (unsigned int)seed;
}

/* Menghasilkan bilangan acak dalam rentang batas_bawah hingga batas_atas (inklusif).
 * I.S. batas_bawah dan batas_atas terdefinisi.
 * F.S. Menghasilkan angka acak dalam rentang yang diminta.
 */
int randomNumber(int batas_bawah, int batas_atas)
{
    if (batas_bawah > batas_atas)
    {
        int temp = batas_bawah;
        batas_bawah = batas_atas;
        batas_atas = temp;
    }

    unsigned int r = nextRandom();
    return batas_bawah + (r % (batas_atas - batas_bawah + 1));
}

/* Menampilkan jumlah Banarich yang dimiliki oleh pengguna selain manager.
 * I.S. Pengguna sudah login.
 * F.S. Jika pengguna valid dan bukan manager, tampilkan saldo Banarich-nya.
 */
void lihatDompet(Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "manager") == 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    printf("Banarich milik Anda saat ini adalah %.2f Banarich.\n", current_user->banarich);
}

/* Menampilkan saldo Banarich rumah sakit (hanya untuk manager).
 * I.S. Pengguna sudah login sebagai manager.
 * F.S. Jika pengguna valid, tampilkan saldo Banarich milik rumah sakit.
 */
void lihatFinansial(Pengguna *current_user, Manager *manager, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    printf("Banarich milik rumah sakit saat ini adalah %.2f Banarich.\n", current_user->banarich);
}

/* Memberikan fitur gacha bagi pasien untuk mendapatkan Banarich secara acak.
 * I.S. Pengguna sudah login sebagai pasien.
 * F.S. Nilai Banarich pasien bertambah sesuai hasil gacha (5–20 Banarich), lalu ditampilkan.
 */
void gachaGaming(Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

    int r = randomNumber(20, 50);
    current_user->banarich += r;
    printf("Mesin Gacha X 2.0 Alpha mengeluarkan %d Banarich.\n", r);
}

/* Helper
 * I.S. : Pasien telah menyelesaikan checkup dengan seorang dokter, dan data pengguna, dokter, serta manager tersedia.
 * F.S. : Saldo banarich pasien berkurang sesuai biaya checkup, lalu dibagi ke saldo dokter (80%) dan manager (20%).
 * Proses : Melakukan transaksi pembayaran checkup dari pasien kepada dokter dan manager sesuai pembagian yang telah ditentukan.
 */
void pembayaranCheckup(DatabasePengguna *db_pengguna, Dokter *dokter, Manager *manager, Pengguna *current_user, int indeks_dokter_dbpengguna)
{
    current_user->banarich -= dokter->biaya;
    dokter->data->banarich += dokter->biaya * 0.8;
    db_pengguna->pengguna[indeks_dokter_dbpengguna].banarich += dokter->biaya * 0.8;
    manager->data->banarich += dokter->biaya * 0.2;
}