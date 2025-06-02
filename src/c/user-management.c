/* File: user_management.c */
/* Berisi fungsi untuk manajemen pengguna: login, registrasi, logout,
   serta tampilan bantuan sesuai role pengguna dalam sistem rumah sakit Nimons */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* I.S. current_user sudah login dengan status_login = true */
/*      current_user memiliki role "manager" */
/* F.S. Menampilkan seluruh pengguna yang tersimpan, termasuk ID, Nama, Role, dan Riwayat Penyakit (jika role = pasien) */
/* Proses : Menampilkan data pengguna yang ada di database */
/*          Data dapat diurutkan berdasarkan ID atau Nama secara ASC atau DESC */
void lihatAkun(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Anda belum login.\n");
    }
    else
    {
        printf("===== Informasi Akun =====\n");
        printf("ID\t\t : %d\n", current_user->id);
        printf("Username\t : %s\n", current_user->username);
        printf("Role\t\t : %s\n", current_user->role);
        if (strcmp(current_user->role, "pasien") == 0)
        {
            int indeks_pasien = searchPasienById(db_pasien, current_user->id);
            printf("Nyawa\t\t : %d\n", db_pasien->pasien[indeks_pasien].nyawa);
        }
        else if (strcmp(current_user->role, "dokter") == 0)
        {
            int indeks_dokter = searchDokterById(db_dokter, current_user->id);
            printf("Nyawa\t\t : %d\n", db_dokter->dokter[indeks_dokter].aura);
            printf("Biaya\t\t : %d\n", db_dokter->dokter[indeks_dokter].biaya);
        }
    }
}

/* I.S. Belum login */
/* F.S. Jika valid, current_user terisi data pengguna, status_login menjadi TRUE */
/* Proses: Menerima input username dan password, lalu mencocokkan dengan data pengguna dalam database */
void loginPengguna(DatabasePengguna *db_pengguna, boolean *status_login, Pengguna *current_user)
{
    if (*status_login == FALSE)
    {
        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);
        printf("\n");

        int found = searchUserByUsername(db_pengguna, username);
        if (found == IDX_UNDEFF)
        {
            printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s\n", username);
            clearInputBuffer();
        }
        else
        {
            if (strcmp(db_pengguna->pengguna[found].password, password) == 0)
            {
                *(current_user) = db_pengguna->pengguna[found];
                *status_login = TRUE;
                if (strcmp(db_pengguna->pengguna[found].role, "manager") == 0)
                {
                    printf("Selamat datang Manager %s!\n", username);
                }
                else if (strcmp(db_pengguna->pengguna[found].role, "dokter") == 0)
                {
                    printf("Selamat datang Dokter %s!\n", username);
                }
                else
                {
                    printf("Selamat datang, %s! Ada keluhan apa?\n", username);
                }
                clearInputBuffer();
            }
            else
            {
                printf("Password salah untuk pengguna bernama %s!\n", username);
                clearInputBuffer();
            }
        }
    }
    else
    {
        printf("Anda sudah login, silakan logout terlebih dahulu!\n");
    }
}

/* I.S. Belum login */
/* F.S. Database pengguna dan pasien bertambah satu elemen baru jika username unik */
/* Proses: Mendaftarkan pengguna baru dengan role "pasien" ke dalam database */
void registerPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, boolean *status_login)
{
    if (*status_login == FALSE)
    {
        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);
        printf("\n");

        int found = caseInsensitiveChecker(&db_pengguna, username);
        if (found != IDX_UNDEFF)
        {
            printf("Registrasi gagal! Username %s sudah terdaftar.\n", username);
        }
        else
        {
            Pengguna pengguna_baru;
            pengguna_baru.id = lastIdxUser(db_pengguna) + 1;
            strcpy(pengguna_baru.username, username);
            strcpy(pengguna_baru.password, password);
            strcpy(pengguna_baru.role, "pasien");
            pengguna_baru.banarich = randomNumber(30, 50);

            addNewUser(db_pengguna, pengguna_baru);

            Pengguna *pengguna_ptr = &db_pengguna->pengguna[db_pengguna->jumlah - 1];
            Pasien pasien_baru;
            pasien_baru.data = pengguna_ptr;
            pasien_baru.berat_badan = 0;
            pasien_baru.detak_jantung = 0;
            pasien_baru.kadar_gula_darah = 0;
            pasien_baru.kadar_kolesterol = 0;
            pasien_baru.nyawa = 3;
            pasien_baru.saturasi_oksigen = 0;
            pasien_baru.status_checkup = FALSE;
            pasien_baru.suhu_tubuh = 0;
            pasien_baru.tekanan_darah_diastolik = 0;
            pasien_baru.tekanan_darah_sistolik = 0;
            pasien_baru.tinggi_badan = 0;
            pasien_baru.trombosit = 0;
            createStack(&pasien_baru.perut);
            createListObat(&pasien_baru.inventory);
            strcpy(pasien_baru.riwayat_penyakit, "");

            addNewPasien(db_pasien, pasien_baru);

            printf("Selamat datang %s! Ada keluhan apa?\n", username);
        }
    }
    else
    {
        printf("Anda sudah Login! Silahkan logout terlebih dahulu untuk registrasi\n");
    }
}

/* I.S. Sudah login */
/* F.S. Password pengguna berhasil diperbarui jika valid */
/* Proses: Mengganti password pengguna jika kode unik (RLE dari username) cocok */
void lupaPassword(DatabasePengguna *db_pengguna, boolean *status_pengguna, Pengguna current_user)
{
    if (*status_pengguna == TRUE)
    {
        char username[100], kode_unik[200];
        printf("Username : ");
        scanf("%s", username);
        printf("Kode Unik: ");
        scanf("%s", kode_unik);

        if (strcmp(username, current_user.username) != 0)
        {
            printf("Maaf, Anda tidak memiliki akses untuk mengubah password pengguna ini!\n");
            return;
        }

        int index_pengguna = IDX_UNDEFF;
        for (int i = 0; i < db_pengguna->kapasitas; i++)
        {
            if (strcmp(db_pengguna->pengguna[i].username, username) == 0)
            {
                index_pengguna = i;
                break;
            }
        }

        if (index_pengguna == IDX_UNDEFF)
        {
            printf("Username tidak terdaftar!\n");
            return;
        }

        // Buat RLE
        int len = strlen(username);
        char *rle_result = (char *)malloc(2 * len + 1); // max RLE size
        if (!rle_result)
        {
            fprintf(stderr, "Memory allocation failed.\n");
            return;
        }

        int count, pos = 0;
        for (int i = 0; i < len; i++)
        {
            count = 1;
            while (i < len - 1 && username[i] == username[i + 1])
            {
                count++;
                i++;
            }
            if (count == 1)
                pos += sprintf(rle_result + pos, "%c", username[i]);
            else
                pos += sprintf(rle_result + pos, "%d%c", count, username[i]);
        }
        rle_result[pos] = '\0';

        if (strcmp(rle_result, kode_unik) == 0)
        {
            printf("Halo %s %s, silahkan daftarkan ulang password anda!\n",
                   db_pengguna->pengguna[index_pengguna].role,
                   db_pengguna->pengguna[index_pengguna].username);
            printf("Password Baru: ");
            scanf("%s", db_pengguna->pengguna[index_pengguna].password);
        }
        else
        {
            printf("Kode unik salah!\n");
        }

        free(rle_result);
    }
    else
    {
        printf("Anda belum Login! silahkan login terlebih dahulu untuk mengganti Password\n");
    }
}

/* Helper */
/* Mengembalikan 1 jika terdapat data manager, 0 jika tidak */
int hitungManager(Manager *manager)
{
    return (strlen(manager->data->username) > 0) ? 1 : 0;
}

/* Helper */
/* Mengembalikan jumlah total dokter dalam database */
int hitungDokter(DatabaseDokter *db_dokter)
{
    return db_dokter->jumlah;
}

/* Helper */
/* Mengembalikan jumlah total pasien dalam database */
int hitungPasien(DatabasePasien *db_pasien)
{
    return db_pasien->jumlah;
}

/* Helper */
/* I.S. Sembarang */
/* F.S. Footnote tampil di layar */
/* Proses: Menampilkan catatan kaki tambahan pada menu bantuan */
void helpFootnote()
{
    printf("Footnote:\n");
    printf("    1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("    2. Jangan lupa untuk memasukkan input yang valid\n");
}

/* Helper */
/* I.S. Tidak login */
/* F.S. Informasi bantuan untuk guest tampil */
/* Proses: Menampilkan menu bantuan untuk pengguna yang belum login */
void helpGuest()
{
    printf("\n=========== HELP ===========\n\n");
    printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
    printf("    1. LOGIN   : Masuk ke dalam akun yang sudah terdaftar\n");
    printf("    2. REGISTER: Membuat akun baru\n");
    printf("    3. EXIT    : Keluar dari program\n\n");
    helpFootnote();
}

/* Helper */
/* I.S. Username dan database pengguna terdefinisi */
/* F.S. Informasi bantuan tampil di layar */
/* Proses: Menampilkan menu bantuan untuk pengguna dengan role manager */
void helpManager(char *username,
                 Manager *mgr,
                 DatabaseDokter *db_dokter,
                 DatabasePasien *db_pasien)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Halo Manager %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT             : Keluar dari akun\n");
    printf("    2. TAMBAH_DOKTER      : Mendaftarkan dokter baru ke sistem\n");
    printf("    3. LIHAT_USER         : Melihat daftar semua pengguna (dokter + pasien)\n");
    printf("    4. LIHAT_PASIEN       : Melihat daftar pasien beserta penyakit mereka\n");
    printf("    5. LIHAT_DOKTER       : Melihat daftar dokter beserta aura mereka\n");
    printf("    6. CARI_USER          : Mencari pengguna (dokter/pasien) berdasarkan ID atau nama\n");
    printf("    7. CARI_PASIEN        : Mencari pasien berdasarkan ID, nama, atau penyakit\n");
    printf("    8. CARI_DOKTER        : Mencari dokter berdasarkan ID atau nama\n");
    printf("    9. ASSIGN_DOKTER      : Menempatkan dokter ke ruangan yang tersedia\n");
    printf("   10. LIHAT_SEMUA_ANTRIAN: Menampilkan seluruh antrian pasien di setiap ruangan\n");
    printf("   11. UBAH_DENAH         : Mengubah konfigurasi denah rumah sakit\n");
    printf("   12. PINDAH_DOKTER      : Memindahkan dokter ke ruangan lain\n");
    printf("   13. LIHAT_FINANSIAL    : Menampilkan laporan finansial\n");
    printf("   14. HELP               : Menampilkan daftar command dan deskripsi singkat\n");
    printf("   15. LUPA_PASSWORD      : Mengganti password akun dengan kode unik\n");
    printf("   16. SAVE               : Menyimpan semua perubahan data ke file eksternal\n");
    printf("   17. EXIT               : Keluar dari program\n\n");
    printf("    - Total Manager : %d\n", hitungManager(mgr));
    printf("    - Total Dokter  : %d\n", hitungDokter(db_dokter));
    printf("    - Total Pasien  : %d\n", hitungPasien(db_pasien));
    helpFootnote();
}

/* Helper */
/* I.S. Username terdefinisi */
/* F.S. Informasi bantuan tampil di layar */
/* Proses: Menampilkan menu bantuan untuk pengguna dengan role dokter */
void helpDokter(char *username)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Halo Dokter %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT       : Keluar dari akun\n");
    printf("    2. DIAGNOSIS    : Melakukan diagnosis pasien berdasarkan kondisi tubuh mereka\n");
    printf("    3. NGOBATIN     : Memberikan obat kepada pasien yang sudah terdiagnosis\n");
    printf("    4. LIHAT_AKUN   : Menampilkan informasi detail akun dokter (nama, role, dll.)\n");
    printf("    5. LIHAT_DENAH  : Menampilkan denah rumah sakit dalam bentuk grid\n");
    printf("    6. LIHAT_RUANGAN: Menampilkan detail ruangan tempat dokter bertugas (kode, kapasitas, pasien)\n");
    printf("    7. LIHAT_DOMPET : Menampilkan saldo dan riwayat transaksi dompet dokter\n");
    printf("    8. LUPA_PASSWORD: Mengganti password jika lupa, dengan memverifikasi kode unik\n");
    printf("    9. HELP         : Menampilkan daftar command dan deskripsi singkat\n");
    printf("   10. SAVE         : Menyimpan perubahan data ke file eksternal\n");
    printf("   11. EXIT         : Keluar dari program\n\n");
    helpFootnote();
}

/* Helper */
/* I.S. Username terdefinisi */
/* F.S. Informasi bantuan tampil di layar */
/* Proses: Menampilkan menu bantuan untuk pengguna dengan role pasien */
void helpPasien(char *username)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Selamat datang, Pasien %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT         : Keluar dari akun\n");
    printf("    2. DAFTAR_CHECKUP : Mendaftarkan diri untuk check-up\n");
    printf("    3. ANTRIAN        : Melihat status antrian\n");
    printf("    4. LIHAT_AKUN     : Menampilkan informasi detail akun kamu (nama, role, dll.)\n");
    printf("    5. LIHAT_DENAH    : Menampilkan denah rumah sakit dalam bentuk grid\n");
    printf("    6. LIHAT_RUANGAN  : Menampilkan detail ruangan tertentu\n");
    printf("    7. SKIP_ANTRIAN   : Meminta untuk melewati giliran dalam antrian\n");
    printf("    8. CANCEL_ANTRIAN : Membatalkan pendaftaran antrian kamu (keluar dari antrian)\n");
    printf("    9. MINUM_OBAT     : Meminum obat yang ada di inventory sesuai urutan dokter\n");
    printf("   10. PULANGDOK      : Memeriksa apakah kamu sudah boleh pulang setelah obat selesai\n");
    printf("   11. PENAWAR        : Mengeluarkan obat terakhir dari perut kembali ke inventory\n");
    printf("   12. GACHA_GAMING   : Bermain mini-game gacha untuk hadiah\n");
    printf("   13. LIHAT_DOMPET   : Menampilkan saldo dan riwayat transaksi dompet kamu\n");
    printf("   14. LUPA_PASSWORD  : Mengganti password jika lupa, dengan memverifikasi kode unik\n");
    printf("   15. HELP           : Menampilkan daftar command dan deskripsi singkat\n");
    printf("   16. SAVE           : Menyimpan perubahan data ke file eksternal\n");
    printf("   17. EXIT           : Keluar dari program\n\n");
    helpFootnote();
}

/* I.S. current_user terisi */
/* F.S. Informasi bantuan tampil di layar */
/* Proses: Menampilkan bantuan (help) sesuai dengan role pengguna yang sedang login */
void help(Pengguna *current_user,
          Manager *manger,
          DatabaseDokter *db_dokter,
          DatabasePasien *db_pasien)
{
    if (strcmp(current_user->role, "") == 0)
    {
        helpGuest();
    }
    else if (strcmp(current_user->role, "manager") == 0)
    {
        helpManager(current_user->username, manger, db_dokter, db_pasien);
    }
    else if (strcmp(current_user->role, "dokter") == 0)
    {
        helpDokter(current_user->username);
    }
    else if (strcmp(current_user->role, "pasien") == 0)
    {
        helpPasien(current_user->username);
    }
}

/* I.S. Sudah login */
/* F.S. current_user kosong, status_login menjadi FALSE */
/* Proses: Logout dari sistem dengan menghapus data current_user */
void logout(boolean *status_login, Pengguna *current_user)
{
    if (*status_login == TRUE)
    {
        current_user->id = 0;
        strcpy(current_user->password, "");
        strcpy(current_user->role, "");
        strcpy(current_user->username, "");
        *status_login = FALSE;
        printf("Sampai jumpa!\n");
    }
    else
    {
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu!\n");
    }
}
