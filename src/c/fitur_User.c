#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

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

            adb_dokterNewUser(db_pengguna, pengguna_baru);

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

void lupaPassword(DatabasePengguna *db_pengguna, boolean *status_pengguna, Pengguna current_user)
{
    if (*status_pengguna == TRUE)
    {
        char username[100], kode_unik[200];
        printf("Username : ");
        scanf("%s", username);
        printf("Kode Unik: ");
        scanf("%s", kode_unik);

        if(strcmp(username, current_user.username) != 0){
            printf("Maaf, Anda tidak memiliki akses untuk mengubah password pengguna ini!\n");
            return ;
        } 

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
                hasil = arr[j+1].aura - arr[j].aura;

            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
                swapDokter(&arr[j], &arr[j + 1]);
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

void lihatUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");
    int mode;
    int order;
    int i;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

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

void lihatPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna current_user)
{
    if (strcmp(current_user.role, "manager") != 0)
    {
        printf("Fitur ini hanya dapat diakses oleh Manager.\n");
        return;
    }
    int mode;
    int order;
    int i;
    int count = 0;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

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

void lihatDokter(DatabaseDokter *db_dokter, Pengguna current_user)
{
    if (strcmp(current_user.role, "manager") != 0)
    {
        printf("Fitur ini hanya dapat diakses oleh Manager.\n");
        return;
    }
    int mode;
    int order;
    int i;
    int count = 0;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n3. Aura\n>>> Pilihan: ");
    scanf("%d", &mode);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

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
    return -1;
}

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
    return -1;
}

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
    return -1;
}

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

boolean pencarianPenyakit(DatabasePasien *db_pasien, char penyakit[])
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
            return TRUE;
    }
    return FALSE;
}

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

    // Pencarian berdasarkan ID
    if (basis_pencarian == 1)
    {
        // Memasukkan ID pencarian dari masukan pengguna
        int ID;
        printf(">>> Masukkan nomor ID user: ");
        scanf("%d", &ID);
        printf("\n");

        // Pencarian indeks dari rekaman data dimana ID_cari = ID_aktual
        int index_cari = binarySearchIDUser(db_pengguna, db_pengguna->jumlah, ID);

        // Kondisi ketika rekaman dimana ID_cari = ID_aktual
        if (index_cari != -1)
        {
            DatabasePengguna db_penggunaDummy;
            copyDatabasePengguna(db_pengguna, &db_penggunaDummy);
            sortingDatabasePengguna(&db_penggunaDummy);

            int index_cari = binarySearchIDUser(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);

            if (index_cari != -1)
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
                printf("-\n");
            }
        }
        // Kondisi ketika tidak ditemukan rekaman dimana ID_cari = ID_aktual
        else
        {
            printf("Tidak ditemukan pengguna dengan nama %d", ID);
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

void cariPasien(DatabasePasien *db_pasien, Pengguna *current_user)
{
    if (strcmp(current_user->role, "manager") == 0)
    {
        int basis_pencarian;
        printf("Cari berdasarkan?\n");
        printf("1. ID\n");
        printf("2. Nama\n");
        printf("3. Penyakit\n");
        printf("\n");
        printf(">>> Pilihan: ");
        scanf("%d", &basis_pencarian);
        printf("\n");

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
    else
    {
        printf("MAAF, ANDA TIDAK PUNYA AKSES!\n");
    }
}

void cariDokter(DatabaseDokter *db_dokter, Pengguna *currentUser)
{
    if (strcmp(currentUser->role, "manager") == 0)
    {
        int basis_pencarian;
        printf("Cari berdasarkan?\n");
        printf("1. ID\n");
        printf("2. Nama\n");
        printf("\n");
        printf(">>> Pilihan: ");
        scanf("%d", &basis_pencarian);
        printf("\n");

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

            int indexCari = -1;
            for (int i = 0; i < db_dokter->jumlah; i++)
            {
                if (strcmp(nama, db_dokter->dokter[i].data->username) == 0)
                {
                    indexCari = i;
                    break;
                }
            }

            if (indexCari != -1)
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
    else
    {
        printf("MAAF, ANDA TIDAK PUNYA AKSES!\n");
    }
}
