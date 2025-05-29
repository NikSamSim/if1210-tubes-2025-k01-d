#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "adt/struct_Manager/struct_Manager.h"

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
        if (found == -1)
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
        if (found != -1)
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

            adb_dokterNewPasien(db_pasien, pasien_baru);

            printf("Selamat datang %s! Ada keluhan apa?\n", username);
        }
    }
    else
    {
        printf("Anda sudah Login! Silahkan logout terlebih dahulu untuk registrasi\n");
    }
}

int hitungManager(Manager *manager)
{
    return (strlen(manager->data.username) > 0) ? 1 : 0;
}

int hitungDokter(DatabaseDokter *db_pengguna_dokter)
{
    return db_pengguna_dokter->jumlah;
}

int hitungPasien(DatabasePasien *db_pengguna_pasien)
{
    return db_pengguna_pasien->jumlah;
}

void helpFootnote()
{
    printf("Footnote:\n");
    printf("    1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("    2. Jangan lupa untuk memasukkan input yang valid\n");
}

void helpGuest()
{
    printf("\n=========== HELP ===========\n\n");
    printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
    printf("    1. LOGIN   : Masuk ke dalam akun yang sudah terdaftar\n");
    printf("    2. REGISTER: Membuat akun baru\n\n");
    helpFootnote();
}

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

void helpDokter(char *username)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Halo Dokter %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT   : Keluar dari akun\n");
    printf("    2. DIAGNOSIS: Melakukan diagnosis pasien\n");
    printf("    3. NGOBATIN : Memberikan obat kepada pasien\n\n");
    helpFootnote();
}

void helpPasien(char *username)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Selamat datang, Pasien %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT         : Keluar dari akun\n");
    printf("    2. DAFTAR_CHECKUP : Mendaftarkan diri untuk check-up\n");
    printf("    3. ANTRIAN        : Melihat status antrian\n\n");
    helpFootnote();
}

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

void lupaPassword(DatabasePengguna *db_pengguna, boolean *status_pengguna)
{
    if (*status_pengguna == TRUE)
    {
        char username[100], kode_unik[200];
        printf("Username : ");
        scanf("%s", username);
        printf("Kode Unik: ");
        scanf("%s", kode_unik);

        int index_pengguna = -1;
        for (int i = 0; i < db_pengguna->kapasitas; i++)
        {
            if (strcmp(db_pengguna->pengguna[i].username, username) == 0)
            {
                index_pengguna = i;
                break;
            }
        }

        if (index_pengguna == -1)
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
                    return -1;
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

void swapDokter(Dokter *a, Dokter *b)
{
    Dokter temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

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

void sortDokter(Dokter arr[], int n, int mode, int ascending)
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
                hasil = arr[j].data->id - arr[j + 1].data->id;
            }
            else
            {
                hasil = bandingkanNama(arr[j].data->username, arr[j + 1].data->username);
            }

            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
            {
                swapDokter(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void deskripsiSort(int mode, int order, const char *tipe)
{
    printf("\nMenampilkan %s dengan ", tipe);

    if (mode == 1)
    {
        printf("ID terurut ");
    }
    else
    {
        printf("nama terurut ");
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

void lihatDenah(Denah d, boolean *status_login)
{
    printf("\n------------- DENAH RUANGAN RUMAH SAKIT NIMONS -------------\n");
    if (*status_login == FALSE)
    {
        printf("--------------------- Login Diperlukan ---------------------\n");
        printf("     LOGIN TERLEBIH DAHULU UNTUK MELIHAT DENAH RUANGAN\n");
        printf("       Gunakan perintah -LOGIN- untuk melakukan login\n");
    }
    else
    {
        printf("\n     ");
        for (int j = 0; j < d.kolom; j++)
        {
            printf(" %d    ", j + 1);
        }
        printf("\n");
        printf("   +");
        for (int j = 0; j < d.kolom; j++)
            printf("-----+");
        for (int i = 0; i < d.baris; i++)
        {
            printf("\n %c |", 'A' + i);
            for (int j = 0; j < d.kolom; j++)
            {
                printf(" %c%d  |", 'A' + i, j + 1);
            }
            printf("\n   +");
            for (int j = 0; j < d.kolom; j++)
                printf("-----+");
        }
        printf("\n");
    }
    printf("------------------------------------------------------------\n");
}

void lihatDetailRuangan(Denah d, DatabasePengguna db_pengguna, boolean *status_login)
{
    char kode[10] = "";
    scanf("%s", kode);
    if (*status_login == FALSE)
    {
        printf("\n---------------------- DETAIL RUANGAN ----------------------\n");
        printf("--------------------- Login Diperlukan ---------------------\n");
        printf("     LOGIN TERLEBIH DAHULU UNTUK MELIHAT DETAIL RUANGAN\n");
        printf("       Gunakan perintah -LOGIN- untuk melakukan login\n");
    }
    else
    {
        int row = kode[0] - 'A';
        int col = atoi(&kode[1]) - 1;

        if (row >= d.baris || col >= d.kolom)
        {
            printf("Kode ruangan tidak valid.\n");
            return;
        }

        Ruangan r = d.grid[row][col];
        printf("\n-------------------- DETAIL RUANGAN %s --------------------\n", kode);
        printf("Kapasitas  : %d\n", d.kapasitas_ruangan);
        if (r.dokter != NULL && r.dokter->data->id != 0)
        {
            printf("Dokter     : Dr. %s\n", r.dokter->data->username);
        }
        else
        {
            printf("Dokter     : -\n");
        }

        printf("Pasien di dalam ruangan:\n");
        if (r.pasien.size == 0 || r.pasien.idxHead->infoint == 0)
        {
            printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
        }
        else
        {
            // Menampilkan pasien yang ada di dalam ruangan
            LinkedListInt *curr = r.pasien.idxHead;
            int nomor = 1;
            while (curr != NULL && curr->infoint != 0)
            {
                int id = curr->infoint;
                for (int j = 0; j < db_pengguna.jumlah; j++)
                {
                    if (db_pengguna.pengguna[j].id == id)
                    {
                        printf("  %d. %s\n", nomor, db_pengguna.pengguna[j].username);
                        break;
                    }
                }
                curr = curr->next;
                nomor++;
            }
        }
    }
    printf("------------------------------------------------------------\n");
}
