/* File : list_pasien.h */
/* ADT Pasien dan DatabasePasien */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#ifndef LIST_PASIEN_H
#define LIST_PASIEN_H

#include "boolean.h"
#include "list_User.h"
#include "list_Obat.h"
#include "stack_Obat.h"
#include "matrix_Denah.h"

/* ************ ADT Pasien ************ */
typedef struct
{
    Pengguna *data;
    char riwayat_penyakit[50];
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int trombosit;
    Stack perut;
    ListObat inventory;
    int nyawa;
    int status_checkup;
} Pasien;

/* ************ ADT Database Pasien ************ */
typedef struct
{
    Pasien *pasien;
    int jumlah;
    int kapasitas;
} DatabasePasien;

/* ************ Konstruktor ************ */
/* Menginisialisasi database pasien kosong dengan kapasitas awal */
void createDatabasePasien(DatabasePasien *db_pasien);
/* I.S. sembarang */
/* F.S. db_pasien terinisialisasi kosong dengan kapasitas awal, pasien dan struktur terkait siap digunakan */

/* ************ Operasi terhadap DatabasePasien ************ */
/* Menambahkan pasien baru ke database, memperbesar kapasitas jika penuh */
void adb_dokterNewPasien(DatabasePasien *db_pasien, Pasien pasien_baru);
/* I.S. db_pasien terdefinisi, pasien_baru siap ditambahkan */
/* F.S. pasien_baru masuk ke dalam db_pasien, kapasitas bertambah jika diperlukan */

/* Mencari indeks pasien berdasarkan username */
int searchPasien(DatabasePasien *db_pasien, const char *username);
/* I.S. db_pasien terdefinisi, username valid */
/* F.S. Mengembalikan indeks pasien dengan username yang dicari atau -1 jika tidak ditemukan */

/* Mencari indeks pasien berdasarkan id */
int searchPasienById(DatabasePasien *db_pasien, int id_pasien);
/* I.S. db_pasien terdefinisi, id_pasien valid */
/* F.S. Mengembalikan indeks pasien dengan id_pasien atau IDX_UNDEFF jika tidak ditemukan */

/* Mencari apakah ada pasien dengan riwayat penyakit tertentu */
boolean searchPasienByPenyakit(DatabasePasien *db_pasien, char penyakit[]);
/* I.S. db_pasien terisi, penyakit adalah string nama penyakit yang dicari */
/* F.S. Mengembalikan TRUE jika ada pasien yang memiliki riwayat penyakit tersebut, FALSE jika tidak */
/* Proses : Melakukan pencarian linear pada array pasien berdasarkan riwayat penyakit */

/* Menghapus pasien dari database dan pengguna terkait di database pengguna */
void deletePasienFromDatabase(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, int indeks_pasien);
/* I.S. db_pengguna, db_pasien terdefinisi, indeks_pasien valid */
/* F.S. Pasien di indeks_pasien dan pengguna terkait dihapus dari database */

/* Menghapus pasien dari ruangan/antrian dan database */
void deletePasien(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pasien *current_pasien, int indeks_pasien);
/* I.S. semua parameter valid dan pasien mungkin berada di ruangan atau antrian */
/* F.S. Pasien dihapus dari ruangan/antrian dan database */

/* ************ Pencarian Pasien di Denah ************ */
/* Mencari posisi pasien di dalam ruangan, mengembalikan indeks ruangan dan posisi pasien */
void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
/* I.S. denah_rs dan db_pengguna_pasien terdefinisi, pasien_dicari valid */
/* F.S. ruangan dan posisi diisi jika pasien ditemukan, tidak berubah jika tidak ditemukan */

/* Mencari posisi pasien dalam antrian ruangan, mengembalikan indeks ruangan dan posisi pasien */
void searchPasienInAntrian(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
/* I.S. denah_rs dan db_pengguna_pasien terdefinisi, pasien_dicari valid */
/* F.S. ruangan dan posisi diisi jika pasien ditemukan dalam antrian, tidak berubah jika tidak ditemukan */

/* Mendapatkan indeks ruangan tempat pasien berada sebagai pasien utama (head) */
int indeksRuanganPasien(Denah *denah_rs, Pasien *current_pasien);
/* I.S. denah_rs dan current_pasien valid */
/* F.S. Mengembalikan indeks ruangan pasien atau IDX_UNDEFF jika tidak ditemukan */

/* *** Fungsi sorting pasien ascending berdasarkan username untuk penyakit tertentu *** */
/* Mengurutkan pasien pada database sementara ascending berdasarkan username */
void sortingPenyakitAss(DatabasePasien *databaseSementara);
/* I.S. databaseSementara berisi pasien tidak terurut */
/* F.S. databaseSementara terurut ascending berdasarkan username pasien */

/* Mengurutkan pasien pada database sementara descending berdasarkan username */
void sortingPenyakitDes(DatabasePasien *databaseSementara);
/* I.S. databaseSementara berisi pasien tidak terurut */
/* F.S. databaseSementara terurut descending berdasarkan username pasien */

/* *** Operasi Salin *** */
/* Menyalin isi database pasien dari asal ke tujuan */
void copyDatabasePasien(const DatabasePasien *asal, DatabasePasien *tujuan);
/* I.S. asal terdefinisi, tujuan bisa kosong */
/* F.S. tujuan menjadi salinan identik dari asal, termasuk isi dan jumlah pasien */

/* ************ Pembersihan ************ */
/* Mengosongkan riwayat penyakit pasien */
void freeRiwayatPenyakit(Pasien *p);
/* I.S. p terdefinisi */
/* F.S. riwayat_penyakit pada pasien dikosongkan */

/* Membebaskan memori database pasien */
void freeDatabasePasien(DatabasePasien *db_pasien);
/* I.S. db_pasien terdefinisi */
/* F.S. Memori yang dipakai oleh pasien dibebaskan, db_pasien menjadi kosong */

#endif