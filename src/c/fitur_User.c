/* File : fitur_User.c */
/* Berisi fungsi-fungsi yang menangani user management */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* Menampilkan semua pengguna di database */

/* Proses : Menampilkan data pengguna yang ada di database */
/*          Data dapat diurutkan berdasarkan ID atau Nama secara ASC atau DESC */
/* I.S. current_user sudah login dengan status_login = true */
/*      current_user memiliki role "manager" */
/* F.S. Menampilkan seluruh pengguna yang tersimpan, termasuk ID, Nama, Role, dan Riwayat Penyakit (jika role = pasien) */
void lihatAkun(DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login)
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
            int indeks_pasien = searchPasienById(db_pengguna_pasien, current_user->id);
            printf("Nyawa\t\t : %d\n", db_pengguna_pasien->pasien[indeks_pasien].nyawa);
        }
    }
}

/* *** Login / Logout / Register *** */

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

        int found = searchUser(db_pengguna, username);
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

            addNewUser(db_pengguna, pengguna_baru);

            Pengguna *pengguna_ptr = &db_pengguna->pengguna[db_pengguna->jumlah - 1];
            Pasien pasien_baru;
            pasien_baru.data = pengguna_ptr;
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

/* Helper */
/* Mengembalikan 1 jika terdapat data manager, 0 jika tidak */
int hitungManager(Manager *manager)
{
    return (strlen(manager->data.username) > 0) ? 1 : 0;
}

/* Helper */
/* Mengembalikan jumlah total dokter dalam database */
int hitungDokter(DatabaseDokter *db_pengguna_dokter)
{
    return db_pengguna_dokter->jumlah;
}

/* Helper */
/* Mengembalikan jumlah total pasien dalam database */
int hitungPasien(DatabasePasien *db_pengguna_pasien)
{
    return db_pengguna_pasien->jumlah;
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
    printf("    2. REGISTER: Membuat akun baru\n\n");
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
    printf("    1. LOGOUT        : Keluar dari akun\n");
    printf("    2. TAMBAH_DOKTER : Mendaftarkan dokter baru ke sistem\n");
    printf("    3. LIHAT_USER    : Melihat daftar pengguna\n\n");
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
    printf("    1. LOGOUT   : Keluar dari akun\n");
    printf("    2. DIAGNOSIS: Melakukan diagnosis pasien\n");
    printf("    3. NGOBATIN : Memberikan obat kepada pasien\n\n");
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
    printf("    3. ANTRIAN        : Melihat status antrian\n\n");
    helpFootnote();
}

/* I.S. current_user terisi */
/* F.S. Informasi bantuan tampil di layar */
/* Proses: Menampilkan bantuan (help) sesuai dengan role pengguna yang sedang login */
void help(Pengguna *current_user,
          Manager *manger,
          DatabaseDokter *db_pengguna_dokter,
          DatabasePasien *db_pengguna_pasien)
{
    if (strcmp(current_user->role, "") == 0)
    {
        helpGuest();
    }
    else if (strcmp(current_user->role, "manager") == 0)
    {
        helpManager(current_user->username, manger, db_pengguna_dokter, db_pengguna_pasien);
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

/* *** Keluar Program *** */

/* I.S. Semua data telah termuat di memori dan program siap untuk ditutup */
/* F.S. Jika pengguna memilih menyimpan (input 'y'), semua data disimpan ke file dan status di-set ke FALSE;
        Jika tidak (input 'n'), langsung keluar tanpa menyimpan, dan status juga di-set ke FALSE */
/* Proses: Menanyakan kepada pengguna apakah ingin menyimpan data sebelum keluar dari program */
void keluarProgram(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *dob, MapObatPenyakit *db_penggunaOP, Manager *manager, boolean *status)
{
    char simpanFile;
    while (TRUE)
    {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf(" %c", &simpanFile);
        if (simpanFile == 'y' || simpanFile == 'n')
            break;
    }
    if (simpanFile == 'y')
    {
        saveFiles(d, db_pengguna, db_pasien, db_dokter, db_penyakit, dob, db_penggunaOP, manager);
        *status = FALSE;
    }
    else
    {
        *status = FALSE;
    }
}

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

/* Membandingkan dua string nama dengan memperhatikan angka di dalamnya */
/* I.S. a dan b adalah string nama */
/* F.S. Mengembalikan nilai perbandingan secara lexikografis dan numerik */
/* Proses: Membandingkan karakter per karakter, menganggap angka sebagai nilai numerik */
int bandingkanNama(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (*a >= '0' && *a <= '9' && *b >= '0' && *b <= '9')
        {
            int num1 = 0;
            int num2 = 0;

            while (*a >= '0' && *a <= '9')
            {
                num1 = num1 * 10 + (*a - '0');
                a++;
            }

            while (*b >= '0' && *b <= '9')
            {
                num2 = num2 * 10 + (*b - '0');
                b++;
            }

            if (num1 != num2)
            {
                return num1 - num2;
            }
        }
        else
        {
            if (*a != *b)
            {
                if (*a > *b)
                {
                    return 1;
                }
                else
                {
                    return IDX_UNDEFF;
                }
            }

            a++;
            b++;
        }
    }

    return *a - *b;
}

void swap(Pengguna *a, Pengguna *b)
{
    Pengguna temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

/* I.S. a dan b menunjuk ke elemen Dokter yang valid */
/* F.S. Isi kedua elemen Dokter tersebut bertukar */
/* Menukar posisi dua elemen Dokter yang ditunjuk oleh pointer a dan b */
void swapDokter(Dokter *a, Dokter *b)
{
    Dokter temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

/* I.S. a dan b menunjuk ke data pengguna yang valid */
/* F.S. Nilai a dan b bertukar tempat */
/* Menukar nilai antara pointer a dan b */
void sort(Pengguna arr[], int n, int mode, int ascending)
{
    int i;
    int j;
    int hasil;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (mode == 1)
            {
                hasil = arr[j].id - arr[j + 1].id;
            }
            else
            {
                hasil = bandingkanNama(arr[j].username, arr[j + 1].username);
            }

            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
            {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

/* I.S. arr terdefinisi dengan n elemen valid */
/* F.S. arr terurut sesuai dengan mode dan arah pengurutan yang dipilih */
/* Mengurutkan array arr yang berisi Dokter sebanyak n elemen */
/* mode = 1 untuk mengurutkan berdasarkan ID */
/* mode != 1 untuk mengurutkan berdasarkan nama (username) */
/* ascending = 1 untuk urutan menaik, 0 untuk urutan menurun */
void sortDokter(Dokter arr[], int n, int mode, int ascending)
{
    int i, j, hasil;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (mode == 1)
                hasil = arr[j].data->id - arr[j + 1].data->id;
            else if (mode == 2)
                hasil = bandingkanNama(arr[j].data->username, arr[j + 1].data->username);
            else // aura
                hasil = arr[j + 1].aura - arr[j].aura;

            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
                swapDokter(&arr[j], &arr[j + 1]);
        }
    }
}

/* I.S. mode dan order diberikan, tipe string menjelaskan tipe data yang disort */
/* F.S. Menampilkan informasi proses sorting ke stdout */
/* Proses: Menampilkan mode sorting (ID/nama) dan urutan (ascending/descending) */
/* Menampilkan deskripsi sorting berdasarkan mode dan order */
void deskripsiSort(int mode, int order, const char *tipe)
{
    printf("\nMenampilkan %s dengan ", tipe);

    if (mode == 1)
    {
        printf("ID terurut ");
    }
    else if (mode == 2)
    {
        printf("nama terurut ");
    }
    else
    {
        printf("aura terurut ");
    }

    if (order == 1)
    {
        printf("ascending...\n");
    }
    else
    {
        printf("descending...\n");
    }
}

/* Menampilkan semua pengguna di database */

/* I.S. current_user sudah login dengan status_login = true */
/*      current_user memiliki role "manager" */
/* F.S. Menampilkan seluruh pengguna yang tersimpan, termasuk ID, Nama, Role, dan Riwayat Penyakit (jika role = pasien) */
/* Proses : Menampilkan data pengguna yang ada di database */
/*          Data dapat diurutkan berdasarkan ID atau Nama secara ASC atau DESC */
void lihatUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");
    int mode;
    int order;
    int i;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    if (mode < 1 || mode > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    if (order < 1 || order > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    Pengguna temp[MAX_USER];

    for (i = 0; i < db_pengguna->jumlah; i++)
    {
        temp[i] = db_pengguna->pengguna[i];
    }

    sort(temp, db_pengguna->jumlah, mode, order == 1);
    deskripsiSort(mode, order, "semua pengguna");

    printf("ID  | Nama       | Role       | Penyakit\n");
    printf("---------------------------------------------\n");

    for (i = 0; i < db_pengguna->jumlah; i++)
    {
        printf("%-3d | %-10s | %-10s | ",
               temp[i].id,
               temp[i].username,
               temp[i].role);
        if (strcmp(temp[i].role, "pasien") != 0)
        {
            printf("- \n");
        }
        else
        {
            int found = searchPasien(db_pasien, temp[i].username);
            if (strlen(db_pasien->pasien[found].riwayat_penyakit) == 0)
            {
                printf("-\n");
            }
            else
            {
                printf("%s\n", db_pasien->pasien[found].riwayat_penyakit);
            }
        }
    }
}

/* Menampilkan semua pengguna dengan role pasien */

/*          Data dapat diurutkan berdasarkan ID atau Nama secara ASC atau DESC */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan ID, Nama, dan Riwayat Penyakit untuk semua pasien */
/* Proses : Menampilkan data pasien yang ada di database */
void lihatPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");

    int mode;
    int order;
    int i;
    int count = 0;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    if (mode < 1 || mode > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    if (order < 1 || order > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    Pengguna temp[MAX_USER];
    for (i = 0; i < db_pengguna->jumlah; i++)
    {
        if (strcmp(db_pengguna->pengguna[i].role, "pasien") == 0)
            temp[count++] = db_pengguna->pengguna[i];
    }

    sort(temp, count, mode, order == 1);
    deskripsiSort(mode, order, "pasien");

    printf("ID  | Nama       | Penyakit\n");
    printf("-------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-3d | %-10s | ",
               temp[i].id,
               temp[i].username);
        int found = searchPasien(db_pasien, temp[i].username);
        if (strlen(db_pasien->pasien[found].riwayat_penyakit) == 0)
        {
            printf("-\n");
        }
        else
        {
            printf("%s\n", db_pasien->pasien[found].riwayat_penyakit);
        }
    }
}

/* Menampilkan semua dokter di database */

/*          Data dapat diurutkan berdasarkan ID, Nama, atau Aura secara ASC atau DESC */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan ID, Nama, dan Aura setiap dokter */
/* Proses : Menampilkan data dokter yang ada di database */
void lihatDokter(DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");

    int mode;
    int order;
    int i;
    int count = 0;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n3. Aura\n>>> Pilihan: ");
    scanf("%d", &mode);

    if (mode < 1 || mode > 3)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    if (order < 1 || order > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    Dokter temp[MAX_USER];
    for (i = 0; i < db_dokter->jumlah; i++)
    {
        temp[count++] = db_dokter->dokter[i];
    }

    sortDokter(temp, count, mode, order == 1);
    deskripsiSort(mode, order, "dokter");

    printf("ID  | Nama     | Aura\n");
    printf("------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-3d | %-8s | %-4d\n", temp[i].data->id, temp[i].data->username, temp[i].aura);
    }
}

/* Helper */
/* I.S. db_pengguna terurut berdasarkan ID, lengthArr adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index pengguna jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array pengguna berdasarkan ID */
int binarySearchIDUser(DatabasePengguna *db_pengguna, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_pengguna->pengguna[mid].id == target)
        {
            return mid;
        }
        else if (db_pengguna->pengguna[mid].id < target)
        {
            left = mid + 1;
        }
        else if (db_pengguna->pengguna[mid].id > target)
        {
            rigth = mid - 1;
        }
    }
    return IDX_UNDEFF;
}

/* Helper */
/* Mencari index pasien berdasarkan ID dengan binary search */
/* I.S. db_pasien terurut berdasarkan ID, lengthArr adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index pasien jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array pasien berdasarkan ID */
int binarySearchIdb_pasienasien(DatabasePasien *db_pasien, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_pasien->pasien[mid].data->id == target)
        {
            return mid;
        }
        else if (db_pasien->pasien[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (db_pasien->pasien[mid].data->id > target)
        {
            rigth = mid - 1;
        }
    }
    return IDX_UNDEFF;
}

/* Helper */
/* Mencari index dokter berdasarkan ID dengan binary search */
/* I.S. db_dokter terurut berdasarkan ID, lengthArr adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index dokter jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array dokter berdasarkan ID */
int binarySearchIdb_dokterokter(DatabaseDokter *db_dokter, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_dokter->dokter[mid].data->id == target)
        {
            return mid;
        }
        else if (db_dokter->dokter[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (db_dokter->dokter[mid].data->id > target)
        {
            rigth = mid - 1;
        }
    }
    return IDX_UNDEFF;
}

/* *** Helper: Fungsi sorting pasien ascending berdasarkan username untuk penyakit tertentu *** */

/* I.S. databaseSementara berisi pasien tidak terurut */
/* F.S. databaseSementara terurut ascending berdasarkan username pasien */
/* Mengurutkan pasien pada database sementara ascending berdasarkan username */
void sortingPenyakitAss(DatabasePasien *databaseSementara)
{
    for (int i = 0; i < databaseSementara->jumlah - 1; i++)
    {
        for (int j = 0; j < databaseSementara->jumlah - i - 1; j++)
        {
            if (strcmp(databaseSementara->pasien[j].data->username,
                       databaseSementara->pasien[j + 1].data->username) > 0)
            {
                // Tukar
                Pasien temp = databaseSementara->pasien[j];
                databaseSementara->pasien[j] = databaseSementara->pasien[j + 1];
                databaseSementara->pasien[j + 1] = temp;
            }
        }
    }
}

/* I.S. databaseSementara berisi pasien tidak terurut */
/* F.S. databaseSementara terurut descending berdasarkan username pasien */
/* Mengurutkan pasien pada database sementara descending berdasarkan username */
void sortingPenyakitDes(DatabasePasien *databaseSementara)
{
    for (int i = 0; i < databaseSementara->jumlah - 1; i++)
    {
        for (int j = 0; j < databaseSementara->jumlah - i - 1; j++)
        {
            if (strcmp(databaseSementara->pasien[j].data->username,
                       databaseSementara->pasien[j + 1].data->username) < 0)
            {
                // Tukar
                Pasien temp = databaseSementara->pasien[j];
                databaseSementara->pasien[j] = databaseSementara->pasien[j + 1];
                databaseSementara->pasien[j + 1] = temp;
            }
        }
    }
}

/* I.S. db_pasien dan penyakit terdefinisi */
/* F.S. Mengembalikan TRUE jika ditemukan pasien dengan penyakit yang cocok, FALSE jika tidak */
/* Proses: Melakukan pencarian linear berdasarkan string riwayat_penyakit */
/* Mengembalikan TRUE jika terdapat pasien dengan riwayat penyakit yang sesuai */
boolean pencarianPenyakit(DatabasePasien *db_pasien, char penyakit[])
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
            return TRUE;
    }
    return FALSE;
}

/* I.S. 'asal' terdefinisi, 'tujuan' bisa kosong */
/* F.S. 'tujuan' menjadi salinan identik dari 'asal', termasuk jumlah dan isi dokter */
/* Proses : Menyalin seluruh isi database dokter dari 'asal' ke 'tujuan' */
void copyDatabasePengguna(const DatabasePengguna *asal, DatabasePengguna *tujuan)
{
    tujuan->kapasitas = asal->kapasitas;
    tujuan->jumlah = asal->jumlah;
    tujuan->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * tujuan->kapasitas);

    for (int i = 0; i < asal->jumlah; i++)
    {
        tujuan->pengguna[i] = asal->pengguna[i];
    }
}

/* I.S. 'asal' terdefinisi, 'tujuan' bisa kosong */
/* F.S. 'tujuan' menjadi salinan identik dari 'asal', termasuk jumlah dan isi dokter */
/* Proses : Menyalin seluruh isi database dokter dari 'asal' ke 'tujuan' */
void copyDatabaseDokter(const DatabaseDokter *asal, DatabaseDokter *tujuan)
{
    tujuan->kapasitas = asal->kapasitas;
    tujuan->jumlah = asal->jumlah;
    tujuan->dokter = (Dokter *)malloc(sizeof(Dokter) * tujuan->kapasitas);
    for (int i = 0; i < asal->jumlah; i++)
    {
        tujuan->dokter[i] = asal->dokter[i];
    }
}

/* Proses: Menyalin isi database pasien dari asal ke tujuan */
/* I.S. asal terdefinisi, tujuan bisa kosong */
/* F.S. tujuan menjadi salinan identik dari asal, termasuk isi dan jumlah pasien */
void copyDatabasePasien(const DatabasePasien *asal, DatabasePasien *tujuan)
{
    tujuan->kapasitas = asal->kapasitas;
    tujuan->jumlah = asal->jumlah;
    tujuan->pasien = (Pasien *)malloc(sizeof(Pasien) * tujuan->kapasitas);

    for (int i = 0; i < asal->jumlah; i++)
    {
        tujuan->pasien[i] = asal->pasien[i];
    }
}

/* I.S. db_pengguna terdefinisi dan berisi data pengguna */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id */
/* Mengurutkan DatabasePengguna berdasarkan ID pengguna secara ascending */
void sortingDatabasePengguna(DatabasePengguna *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->pengguna[j].id > db_pengguna->pengguna[j + 1].id)
            {
                Pengguna temp = db_pengguna->pengguna[j];
                db_pengguna->pengguna[j] = db_pengguna->pengguna[j + 1];
                db_pengguna->pengguna[j + 1] = temp;
            }
        }
    }
}

/* I.S. db_pengguna terdefinisi dan berisi data dokter */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id pada data dokter */
/* Mengurutkan DatabaseDokter berdasarkan ID dokter secara ascending */
void sortingDatabaseDokter(DatabaseDokter *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->dokter[j].data->id > db_pengguna->dokter[j + 1].data->id)
            {
                Dokter temp = db_pengguna->dokter[j];
                db_pengguna->dokter[j] = db_pengguna->dokter[j + 1];
                db_pengguna->dokter[j + 1] = temp;
            }
        }
    }
}

/* I.S. db_pengguna terdefinisi dan berisi data pasien */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id pada data pasien */
/* Mengurutkan DatabasePasien berdasarkan ID pasien secara ascending */
void sortingDatabasePasien(DatabasePasien *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->pasien[j].data->id > db_pengguna->pasien[j + 1].data->id)
            {
                Pasien temp = db_pengguna->pasien[j];
                db_pengguna->pasien[j] = db_pengguna->pasien[j + 1];
                db_pengguna->pasien[j + 1] = temp;
            }
        }
    }
}

/* I.S. current_user sudah login dengan status_login = true dan role "manager" */
/* F.S. Menampilkan data pengguna yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian pengguna */
/* Mencari pengguna berdasarkan ID atau Nama */
void cariUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *currentUser, boolean *status_login)
{
    validasiAkses(currentUser, status_login, "manager");

    int basis_pencarian;
    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf("\n");
    printf(">>> Pilihan: ");
    scanf("%d", &basis_pencarian);
    printf("\n");

    if (basis_pencarian < 1 || basis_pencarian > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    // Pencarian berdasarkan ID
    if (basis_pencarian == 1)
    {
        // Memasukkan ID pencarian dari masukan pengguna
        int ID;
        printf(">>> Masukkan nomor ID user: ");
        scanf("%d", &ID);
        printf("\n");

        // Pencarian indeks dari rekaman data dimana ID_cari = ID_aktual
        DatabasePengguna db_penggunaDummy;
        copyDatabasePengguna(db_pengguna, &db_penggunaDummy);
        sortingDatabasePengguna(&db_penggunaDummy);
        int index_cari = binarySearchIDUser(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);
        if (index_cari != IDX_UNDEFF)
        {
            printf("+-----+----------------+------------+----------------------+\n");
            printf("| ID  | Nama           | Role       | Penyakit             |\n");
            printf("+-----+----------------+------------+----------------------+\n");
            printf("| %-3d | %-14s | %-10s | ",
                   db_penggunaDummy.pengguna[index_cari].id,
                   db_penggunaDummy.pengguna[index_cari].username,
                   db_penggunaDummy.pengguna[index_cari].role);
            if (strcmp(db_penggunaDummy.pengguna[index_cari].role, "pasien") == 0)
            {
                int index_pasien = searchPasien(db_pasien, db_penggunaDummy.pengguna[index_cari].username);
                if (strlen(db_pasien->pasien[index_pasien].riwayat_penyakit) == 0)
                {
                    printf("%-20s |\n", "-");
                }
                else
                {
                    printf("%-20s |\n", db_pasien->pasien[index_pasien].riwayat_penyakit);
                }
            }
            else
            {
                printf("%-20s |\n", "-");
            }
            printf("+-----+----------------+------------+----------------------+\n");
        }
        else
        {
            printf("Tidak ditemukan pengguna dengan ID %d", ID);
        }
    }
    // Pencarian berdasarkan Nama
    else if (basis_pencarian == 2)
    {
        // Pemasukan nama yang ingin dicari dari pengguna
        printf("Masukkan nama Pengguna: ");
        char nama[100];
        scanf("%s", nama);

        // Pencarian menggunakan algoritma sekuensial
        int index_cari = caseInsensitiveChecker(&db_pengguna, nama);

        // Kondisi ketika ada rekaman dimana nama_cari = nama_rekaman
        if (index_cari != -1)
        {
            printf("Menampilkan pengguna dengan nama... %s\n", nama);
            printf("ID  | Nama           | Role       | Penyakit\n");
            printf("----------------------------------------------\n");
            printf("%d   | %s          | %s    | ", db_pengguna->pengguna[index_cari].id, db_pengguna->pengguna[index_cari].username, db_pengguna->pengguna[index_cari].role);
            if (strcmp(db_pengguna->pengguna[index_cari].role, "pasien") == 0)
            {
                int index_pasien = searchPasien(db_pasien, db_pengguna->pengguna[index_cari].username);
                if (strlen(db_pasien->pasien[index_pasien].riwayat_penyakit) == 0)
                {
                    printf("-\n");
                }
                else
                {
                    printf("%s\n", db_pasien->pasien[index_pasien].riwayat_penyakit);
                }
            }
            else
            {
                printf("-\n");
            }
        }
        // Kondisi ketika tidak ada rekaman dimana nama_cari = nama_rekaman
        else
        {
            printf("Tidak ditemukan pengguna dengan nama %s\n", nama);
        }
    }
}

/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan data pasien yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian pasien */
/* Mencari pasien berdasarkan ID, Nama, atau Penyakit */
void cariPasien(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");

    int basis_pencarian;
    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf("3. Penyakit\n");
    printf("\n");
    printf(">>> Pilihan: ");
    scanf("%d", &basis_pencarian);
    printf("\n");

    if (basis_pencarian < 1 || basis_pencarian > 3)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    if (basis_pencarian == 1)
    {
        int ID;
        printf(">>> Masukkan nomor ID pasien: ");
        scanf("%d", &ID);
        printf("\n");

        DatabasePasien db_penggunaDummy;
        copyDatabasePasien(db_pasien, &db_penggunaDummy);
        sortingDatabasePasien(&db_penggunaDummy);

        int indeks_cari = binarySearchIdb_pasienasien(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);

        if (indeks_cari != -1)
        {
            printf("Menampilkan pengguna dengan nomor ID %d...\n", ID);
            printf("+-----+----------------+----------------------+\n");
            printf("| ID  | Nama           | Penyakit             |\n");
            printf("+-----+----------------+----------------------+\n");
            printf("| %-3d | %-14s | ", db_penggunaDummy.pasien[indeks_cari].data->id, db_penggunaDummy.pasien[indeks_cari].data->username);
            if (strlen(db_penggunaDummy.pasien[indeks_cari].riwayat_penyakit) == 0)
                printf("%-20s |\n", "-");
            else
                printf("%-20s |\n", db_penggunaDummy.pasien[indeks_cari].riwayat_penyakit);
            printf("+-----+----------------+----------------------+\n");
        }
        else
        {
            printf("Tidak ditemukan pasien dengan nomor ID %d\n", ID);
        }
    }
    else if (basis_pencarian == 2)
    {
        printf("Masukkan nama Pengguna: ");
        char nama[100];
        scanf("%s", nama);

        int indeks_cari = searchPasien(db_pasien, nama);

        if (indeks_cari != -1)
        {
            printf("Menampilkan pasien dengan nama %s ... \n", nama);
            printf("+-----+----------------+----------------------+\n");
            printf("| ID  | Nama           | Penyakit             |\n");
            printf("+-----+----------------+----------------------+\n");
            printf("| %-3d | %-14s | ", db_pasien->pasien[indeks_cari].data->id, db_pasien->pasien[indeks_cari].data->username);
            if (strlen(db_pasien->pasien[indeks_cari].riwayat_penyakit) == 0)
                printf("%-20s |\n", "-");
            else
                printf("%-20s |\n", db_pasien->pasien[indeks_cari].riwayat_penyakit);
            printf("+-----+----------------+----------------------+\n");
        }
        else
        {
            printf("Tidak ditemukan pasien dengan nama %s\n", nama);
        }
    }
    else if (basis_pencarian == 3)
    {
        char penyakit[100];
        printf(">>> Masukkan nama penyakit: ");
        getchar();
        fgets(penyakit, sizeof(penyakit), stdin);
        penyakit[strcspn(penyakit, "\n")] = '\0';

        if (pencarianPenyakit(db_pasien, penyakit))
        {
            int basis_pengurutan, urutan_sort;
            printf("Urutkan berdasarkan?\n");
            printf("1. ID\n");
            printf("2. Nama\n");
            printf("\n>>> Pilihan: ");
            scanf("%d", &basis_pengurutan);
            printf("\n");

            printf("Urutan sort?\n");
            printf("1. ASC (A-Z)\n");
            printf("2. DESC (Z-A)\n");
            printf("\n>>> Pilihan: ");
            scanf("%d", &urutan_sort);
            printf("\n");

            printf("Menampilkan pasien dengan penyakit %s...\n", penyakit);
            printf("+-----+----------------+----------------------+\n");
            printf("| ID  | Nama           | Penyakit             |\n");
            printf("+-----+----------------+----------------------+\n");

            if (basis_pengurutan == 1 && urutan_sort == 1)
            {
                for (int i = 0; i < db_pasien->jumlah; i++)
                {
                    if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
                    {
                        printf("| %-3d | %-14s | %-20s |\n", db_pasien->pasien[i].data->id, db_pasien->pasien[i].data->username,
                               strlen(db_pasien->pasien[i].riwayat_penyakit) ? db_pasien->pasien[i].riwayat_penyakit : "-");
                    }
                }
            }
            else if (basis_pengurutan == 1 && urutan_sort == 2)
            {
                for (int i = db_pasien->jumlah - 1; i >= 0; i--)
                {
                    if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
                    {
                        printf("| %-3d | %-14s | %-20s |\n", db_pasien->pasien[i].data->id, db_pasien->pasien[i].data->username,
                               strlen(db_pasien->pasien[i].riwayat_penyakit) ? db_pasien->pasien[i].riwayat_penyakit : "-");
                    }
                }
            }
            else if (basis_pengurutan == 2 && urutan_sort == 1)
            {
                DatabasePasien databaseSementara;
                createDatabasePasien(&databaseSementara);
                databaseSementara.jumlah = db_pasien->jumlah;
                for (int i = 0; i < databaseSementara.jumlah; i++)
                {
                    databaseSementara.pasien = db_pasien->pasien;
                }
                sortingPenyakitAss(&databaseSementara);

                for (int i = 0; i < databaseSementara.jumlah; i++)
                {
                    if (strcmp(databaseSementara.pasien[i].riwayat_penyakit, penyakit) == 0)
                    {
                        printf("| %-3d | %-14s | %-20s |\n", databaseSementara.pasien[i].data->id, databaseSementara.pasien[i].data->username,
                               strlen(databaseSementara.pasien[i].riwayat_penyakit) ? databaseSementara.pasien[i].riwayat_penyakit : "-");
                    }
                }
            }
            else if (basis_pengurutan == 2 && urutan_sort == 2)
            {
                DatabasePasien databaseSementara;
                createDatabasePasien(&databaseSementara);
                databaseSementara.jumlah = db_pasien->jumlah;
                for (int i = 0; i < databaseSementara.jumlah; i++)
                {
                    databaseSementara.pasien = db_pasien->pasien;
                }

                sortingPenyakitDes(&databaseSementara);
                for (int i = 0; i < databaseSementara.jumlah; i++)
                {
                    if (strcmp(databaseSementara.pasien[i].riwayat_penyakit, penyakit) == 0)
                    {
                        printf("| %-3d | %-14s | %-20s |\n", databaseSementara.pasien[i].data->id, databaseSementara.pasien[i].data->username,
                               strlen(databaseSementara.pasien[i].riwayat_penyakit) ? databaseSementara.pasien[i].riwayat_penyakit : "-");
                    }
                }
            }

            printf("+-----+----------------+----------------------+\n");
        }
        else
        {
            printf("Tidak ada pasien dengan penyakit %s!\n", penyakit);
        }
    }
}

/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan data dokter yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian dokter */
/* Mencari dokter berdasarkan ID atau Nama */
void cariDokter(DatabaseDokter *db_dokter, Pengguna *currentUser, boolean *status_login)
{
    validasiAkses(currentUser, status_login, "manager");

    int basis_pencarian;
    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf("\n");
    printf(">>> Pilihan: ");
    scanf("%d", &basis_pencarian);
    printf("\n");

    if (basis_pencarian < 1 || basis_pencarian > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    // Pencarian berdasarkan ID
    if (basis_pencarian == 1)
    {
        int ID;
        printf(">>> Masukkan nomor ID Dokter: ");
        scanf("%d", &ID);
        printf("\n");

        DatabaseDokter db_penggunaDummy;
        copyDatabaseDokter(db_dokter, &db_penggunaDummy);
        sortingDatabaseDokter(&db_penggunaDummy);
        int indexData = binarySearchIdb_dokterokter(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);

        if (indexData != -1)
        {
            printf("Menampilkan Dokter dengan nomor ID %d...\n", ID);
            printf("+-----+----------------+----------------------+\n");
            printf("| ID  | Nama           | Penyakit             |\n");
            printf("+-----+----------------+----------------------+\n");
            printf("| %-3d | %-14s | %-20s |\n", db_penggunaDummy.dokter[indexData].data->id, db_penggunaDummy.dokter[indexData].data->username, "-");
            printf("+-----+----------------+----------------------+\n");
        }
        else
        {
            printf("Tidak ditemukan Dokter dengan nomor ID %d\n", ID);
        }
    }
    // Pencarian berdasarkan Nama
    else if (basis_pencarian == 2)
    {
        printf("Masukkan nama Dokter: ");
        char nama[100];
        scanf("%s", nama);

        int indexCari = searchDokterByUsername(db_dokter, nama);
        for (int i = 0; i < db_dokter->jumlah; i++)

            if (indexCari != IDX_UNDEFF)
            {
                printf("Menampilkan Dokter dengan nama %s... \n", nama);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");
                printf("| %-3d | %-14s | %-20s |\n", db_dokter->dokter[indexCari].data->id, db_dokter->dokter[indexCari].data->username, "-");
                printf("+-----+----------------+----------------------+\n");
            }
            else
            {
                printf("Tidak ditemukan Dokter dengan nama %s\n", nama);
            }
    }
}
