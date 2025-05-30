/* File : obat_pasien.h
 * Deskripsi : Modul yang mengelola interaksi pasien dengan obat,
 *             termasuk minum obat, minum penawar, dan pulang dari dokter.
 */

#ifndef OBAT_PASIEN_H
#define OBAT_PASIEN_H

#include <stdio.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/matrix_Denah/matrix_Denah.h"
#include "adt/map_PenyakitObat/map_PenyakitObat.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/stack_Obat/stack_Obat.h"
#include "adt/queue_Pasien/queue_Pasien.h"
#include "adt/linkedlist_Int/linkedlist_Int.h"

/* Define konstanta */
#define IDX_UNDEFF -1 /* Indeks tidak terdefinisi / tidak ditemukan */

/* *** Menampilkan indikator nyawa pasien *** */
void printNyawa(int nyawa);
/* Proses : Menampilkan visual indikator nyawa pasien dengan simbol lingkaran merah (nyawa) dan hitam (kehilangan nyawa).
 * I.S.    nyawa >= 0 dan <= 3
 * F.S.    Indikator nyawa tercetak di layar. */

/* *** Prosedur pengobatan pasien *** */
void ngobatin(Pengguna *current_user, Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, MapObatPenyakit *m, boolean *status_login);
/* Proses : Dokter memberikan obat kepada pasien berdasarkan penyakit yang telah didiagnosis */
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

/* *** Prosedur pasien minum obat dari inventory *** */
void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePengguna *db_pengguna, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Pasien memilih obat dari inventory dan meminumnya. Jika salah obat, nyawa berkurang.
 *          Jika nyawa pasien habis, pasien dihapus dari rumah sakit dan logout otomatis.
 * I.S.    current_user sudah login sebagai pasien, data pasien ada di db_pasien.
 * F.S.    Obat yang diminum dihapus dari inventory dan dimasukkan ke dalam stack perut.
 *         Nyawa pasien terupdate, pasien bisa dihapus jika nyawa habis. */

/* *** Prosedur pasien minum penawar untuk mengeluarkan obat dari perut *** */
void minumPenawar(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Mengeluarkan obat terakhir yang diminum dari perut pasien dan memasukkannya kembali ke inventory,
 *          serta menambah nyawa pasien jika masih kurang dari maksimum (3).
 * I.S.    current_user sudah login sebagai pasien, data pasien ada di db_pasien, dan perut tidak kosong.
 * F.S.    Obat terakhir dikeluarkan dari stack perut dan dimasukkan ke inventory pasien.
 *         Nyawa pasien bertambah maksimal 3. */

/* *** Prosedur pasien melakukan proses pulang dari dokter *** */
void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Memeriksa kondisi pasien dan obat yang sudah diminum. Jika pasien sembuh,
 *          pasien keluar dari antrian dan dapat pulang. Jika belum sembuh, diberikan informasi obat yang harus diminum.
 * I.S.    current_user sudah login sebagai pasien, data pasien ada di db_pasien.
 * F.S.    Jika sembuh, pasien keluar dari antrian dokter.
 *         Jika belum sembuh, pasien diberi informasi urutan obat yang harus diminum. */

#endif // OBAT_PASIEN_H
