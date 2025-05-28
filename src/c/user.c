#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void createDatabaseUser(DatabasePengguna *db)
{
    db->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void addNewUser(DatabasePengguna *db, Pengguna pengguna_baru)
{
    if (db->jumlah >= db->kapasitas)
    {
        db->kapasitas *= 2;
        Pengguna *slot_baru = realloc(db->pengguna, sizeof(Pengguna) * db->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db->pengguna = slot_baru;
    }
    db->pengguna[db->jumlah++] = pengguna_baru;
}

boolean isDatabaseUserEmpty(DatabasePengguna *db)
{
    return db->jumlah == 0;
}

int searchUser(DatabasePengguna *db, const char *username)
{
    for (int i = 0; i < db->jumlah; i++)
    {
        if (strcmp(db->pengguna[i].username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void deleteUser(DatabasePengguna *db, int idx)
{
    for (int i = idx; i < db->jumlah; i++)
    {
        db->pengguna[i] = db->pengguna[i + 1];
    }
    db->jumlah--;
}

void toLower(char *s)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
        {
            s[i] = s[i] + ('a' - 'A');
        }
    }
}

int caseInsensitiveChecker(DatabasePengguna **db, const char *username)
{
    char copy_username[MAX_CAPACITY];
    strcpy(copy_username, username);
    toLower(copy_username);

    for (int i = 0; i < (*db)->jumlah; i++)
    {
        char copy_data_username[MAX_CAPACITY];
        strcpy(copy_data_username, (*db)->pengguna[i].username);
        toLower(copy_data_username);
        if (strcmp(copy_data_username, copy_username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void freeDatabasePengguna(DatabasePengguna *db)
{
    free(db->pengguna);
    db->pengguna = NULL;
    db->jumlah = 0;
    db->kapasitas = 0;
}

void lihatAkun(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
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
    }
}

void loadUser(char *nama_folder_buka, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, Manager *manager)
{
    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_buka);
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        printf("File user.csv tidak ditemukan.\n");
        return;
    }

    char buffer[1024];
    fgets(buffer, sizeof(buffer), file); // skip header

    while (fgets(buffer, sizeof(buffer), file))
    {
        Pengguna p;
        memset(&p, 0, sizeof(Pengguna));

        int substring = 1, j = 0;
        char temp[MAX_CAPACITY];
        Pasien pas;
        int is_pasien = 0;

        for (int k = 0;; k++)
        {
            char c = buffer[k];
            if (c == ';' || c == '\n' || c == '\0') // <-- PEMISAH DIPERBARUI
            {
                temp[j] = '\0';

                if (substring == 1)
                    p.id = atoi(temp);
                else if (substring == 2)
                    strcpy(p.username, temp);
                else if (substring == 3)
                    strcpy(p.password, temp);
                else if (substring == 4)
                    strcpy(p.role, temp);
                else
                {
                    if (strcmp(p.role, "pasien") == 0)
                    {
                        if (!is_pasien)
                        {
                            memset(&pas, 0, sizeof(Pasien));
                            pas.data = malloc(sizeof(Pengguna));
                            *(pas.data) = p;
                            is_pasien = 1;

                            createListObat(&pas.inventory);
                            createStack(&pas.perut);
                            pas.nyawa = 3;
                        }
                        if (substring == 5)
                            strcpy(pas.riwayat_penyakit, temp);
                        else if (substring == 6)
                            pas.suhu_tubuh = atof(temp);
                        else if (substring == 7)
                            pas.tekanan_darah_sistolik = atoi(temp);
                        else if (substring == 8)
                            pas.tekanan_darah_diastolik = atoi(temp);
                        else if (substring == 9)
                            pas.detak_jantung = atoi(temp);
                        else if (substring == 10)
                            pas.saturasi_oksigen = atof(temp);
                        else if (substring == 11)
                            pas.kadar_gula_darah = atoi(temp);
                        else if (substring == 12)
                            pas.berat_badan = atof(temp);
                        else if (substring == 13)
                            pas.tinggi_badan = atoi(temp);
                        else if (substring == 14)
                            pas.kadar_kolesterol = atoi(temp);
                        else if (substring == 15)
                        {
                            pas.trombosit = atoi(temp);
                        }
                    }
                }

                substring++;
                j = 0;

                if (c == '\0' || c == '\n')
                    break;
            }
            else
            {
                temp[j++] = c;
            }
        }

        addNewUser(db, p);

        if (strcmp(p.role, "pasien") == 0)
        {
            addNewPasien(dp, pas);
        }
        else if (strcmp(p.role, "dokter") == 0)
        {
            addNewDokter(dd, p);
        }
        else if (strcmp(p.role, "manager") == 0)
        {
            manager->data = p;
        }
    }

    fclose(file);
}

void saveUser(DatabasePengguna *db, DatabasePasien *dp, const char *nama_folder_tutup)
{
    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_tutup);
    FILE *file = fopen(path, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file user.csv.\n");
        return;
    }

    fprintf(file, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;trombosit\n");

    int idx_pasien = 0;

    for (int i = 0; i < db->jumlah; i++)
    {
        fprintf(file, "%d;%s;%s;%s", db->pengguna[i].id, db->pengguna[i].username, db->pengguna[i].password, db->pengguna[i].role);

        if (strcmp(db->pengguna[i].role, "pasien") == 0)
        {
            Pasien pasien = dp->pasien[idx_pasien];
            fprintf(file, ";%s;%f;%d;%d;%d;%f;%d;%f;%d;%d;%d\n",
                    pasien.riwayat_penyakit,
                    pasien.suhu_tubuh,
                    pasien.tekanan_darah_sistolik,
                    pasien.tekanan_darah_diastolik,
                    pasien.detak_jantung,
                    pasien.saturasi_oksigen,
                    pasien.kadar_gula_darah,
                    pasien.berat_badan,
                    pasien.tinggi_badan,
                    pasien.kadar_kolesterol,
                    pasien.trombosit);
            idx_pasien++;
        }
        else
        {
            fprintf(file, ";;;;;;;;;;;\n");
        }
    }
    printf("Berhasil menyimpan data di folder data %s!\n", nama_folder_tutup);

    fclose(file);
}

void loginPengguna(DatabasePengguna *db, boolean *status_login, Pengguna *current_user)
{
    if (*status_login == FALSE)
    {
        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);
        printf("\n");

        int found = searchUser(db, username);
        if (found == -1)
        {
            printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s\n", username);
            clearInputBuffer();
        }
        else
        {
            if (strcmp(db->pengguna[found].password, password) == 0)
            {
                *(current_user) = db->pengguna[found];
                *status_login = TRUE;
                if (strcmp(db->pengguna[found].role, "manager") == 0)
                {
                    printf("Selamat datang Manager %s!\n", username);
                }
                else if (strcmp(db->pengguna[found].role, "dokter") == 0)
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

void registerPasien(DatabasePengguna *db, DatabasePasien *dp, boolean *status_login)
{
    if (*status_login == FALSE)
    {
        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);
        printf("\n");

        int found = caseInsensitiveChecker(&db, username);
        if (found != -1)
        {
            printf("Registrasi gagal! Username %s sudah terdaftar.\n", username);
        }
        else
        {
            Pengguna pengguna_baru;
            pengguna_baru.id = lastIdxUser(db) + 1;
            strcpy(pengguna_baru.username, username);
            strcpy(pengguna_baru.password, password);
            strcpy(pengguna_baru.role, "pasien");

            addNewUser(db, pengguna_baru);

            Pengguna *pengguna_ptr = &db->pengguna[db->jumlah - 1];
            Pasien pasien_baru;
            pasien_baru.data = pengguna_ptr;
            createStack(&pasien_baru.perut);
            createListObat(&pasien_baru.inventory);
            strcpy(pasien_baru.riwayat_penyakit, "");

            addNewPasien(dp, pasien_baru);

            printf("Selamat pagi %s! Ada keluhan apa?\n", username);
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

int hitungDokter(DatabaseDokter *db_dokter)
{
    return db_dokter->jumlah;
}

int hitungPasien(DatabasePasien *db_pasien)
{
    return db_pasien->jumlah;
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
                 DatabaseDokter *dd,
                 DatabasePasien *dp)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Halo Manager %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT        : Keluar dari akun\n");
    printf("    2. TAMBAH_DOKTER : Mendaftarkan dokter baru ke sistem\n");
    printf("    3. LIHAT_USER    : Melihat daftar pengguna\n\n");
    printf("    - Total Manager : %d\n", hitungManager(mgr));
    printf("    - Total Dokter  : %d\n", hitungDokter(dd));
    printf("    - Total Pasien  : %d\n", hitungPasien(dp));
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

void keluarProgram(Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabasePenyakit *dpy, DatabaseObat *dob, MapObatPenyakit *dbOP, Manager *manager, boolean *status)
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
        saveFiles(d, db, dp, dd, dpy, dob, dbOP, manager);
        *status = FALSE;
    }
    else
    {
        *status = FALSE;
    }
}

void lupaPassword(DatabasePengguna *db, boolean *status_pengguna)
{
    if (*status_pengguna == TRUE)
    {
        char username[100], kode_unik[200];
        printf("Username : ");
        scanf("%s", username);
        printf("Kode Unik: ");
        scanf("%s", kode_unik);

        int index_pengguna = -1;
        for (int i = 0; i < db->kapasitas; i++)
        {
            if (strcmp(db->pengguna[i].username, username) == 0)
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
                   db->pengguna[index_pengguna].role,
                   db->pengguna[index_pengguna].username);
            printf("Password Baru: ");
            scanf("%s", db->pengguna[index_pengguna].password);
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

void printDataPengguna(DatabasePengguna *db, DatabasePasien *dp)
{
    printf("id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;kadar_kolesterol_ldl;trombosit\n");

    for (int i = 0; i < db->jumlah; i++)
    {
        Pengguna user = db->pengguna[i];

        if (strcmp(user.role, "pasien") == 0)
        {
            Pasien *p = NULL;
            for (int j = 0; j < dp->jumlah; j++)
            {
                if (dp->pasien[j].data->id == user.id)
                {
                    p = &dp->pasien[j];
                    break;
                }
            }

            if (p != NULL)
            {
                printf("%d;%s;%s;%s;%s;%f;%d;%d;%d;%f;%d;%f;%d;%d;%d\n",
                       user.id, user.username, user.password, user.role,
                       p->riwayat_penyakit,
                       p->suhu_tubuh,
                       p->tekanan_darah_sistolik,
                       p->tekanan_darah_diastolik,
                       p->detak_jantung,
                       p->saturasi_oksigen,
                       p->kadar_gula_darah,
                       p->berat_badan,
                       p->tinggi_badan,
                       p->kadar_kolesterol,
                       p->trombosit);
            }
        }
        else
        {
            printf("%d;%s;%s;%s;;;;;;;;;;;;\n", user.id, user.username, user.password, user.role);
        }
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

void lihatUser(DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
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

    for (i = 0; i < db->jumlah; i++)
    {
        temp[i] = db->pengguna[i];
    }

    sort(temp, db->jumlah, mode, order == 1);
    deskripsiSort(mode, order, "semua pengguna");

    printf("ID  | Nama       | Role       | Penyakit\n");
    printf("---------------------------------------------\n");

    for (i = 0; i < db->jumlah; i++)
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
            int found = searchPasien(dp, temp[i].username);
            if (strlen(dp->pasien[found].riwayat_penyakit) == 0)
            {
                printf("-\n");
            }
            else
            {
                printf("%s\n", dp->pasien[found].riwayat_penyakit);
            }
        }
    }
}

void lihatPasien(DatabasePengguna *db, DatabasePasien *dp, Pengguna current_user)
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
    for (i = 0; i < db->jumlah; i++)
    {
        if (strcmp(db->pengguna[i].role, "pasien") == 0)
            temp[count++] = db->pengguna[i];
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
        int found = searchPasien(dp, temp[i].username);
        if (strlen(dp->pasien[found].riwayat_penyakit) == 0)
        {
            printf("-\n");
        }
        else
        {
            printf("%s\n", dp->pasien[found].riwayat_penyakit);
        }
    }
}

void lihatDokter(DatabaseDokter *dd, Pengguna current_user)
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

    Dokter temp[MAX_USER];
    for (i = 0; i < dd->jumlah; i++)
    {
        temp[count++] = dd->dokter[i];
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

int binarySearchIDUser(DatabasePengguna *db, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db->pengguna[mid].id == target)
        {
            return mid;
        }
        else if (db->pengguna[mid].id < target)
        {
            left = mid + 1;
        }
        else if (db->pengguna[mid].id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}

int binarySearchIDPasien(DatabasePasien *dp, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (dp->pasien[mid].data->id == target)
        {
            return mid;
        }
        else if (dp->pasien[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (dp->pasien[mid].data->id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}

int binarySearchIdDokter(DatabaseDokter *dd, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (dd->dokter[mid].data->id == target)
        {
            return mid;
        }
        else if (dd->dokter[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (dd->dokter[mid].data->id > target)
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

boolean pencarianPenyakit(DatabasePasien *dp, char penyakit[])
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        if (strcmp(dp->pasien[i].riwayat_penyakit, penyakit) == 0)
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

void sortingDatabasePengguna(DatabasePengguna *db)
{
    for (int i = 0; i < db->jumlah - 1; i++)
    {
        for (int j = 0; j < db->jumlah - i - 1; j++)
        {
            if (db->pengguna[j].id > db->pengguna[j + 1].id)
            {
                Pengguna temp = db->pengguna[j];
                db->pengguna[j] = db->pengguna[j + 1];
                db->pengguna[j + 1] = temp;
            }
        }
    }
}

void sortingDatabaseDokter(DatabaseDokter *db)
{
    for (int i = 0; i < db->jumlah - 1; i++)
    {
        for (int j = 0; j < db->jumlah - i - 1; j++)
        {
            if (db->dokter[j].data->id > db->dokter[j + 1].data->id)
            {
                Dokter temp = db->dokter[j];
                db->dokter[j] = db->dokter[j + 1];
                db->dokter[j + 1] = temp;
            }
        }
    }
}

void sortingDatabasePasien(DatabasePasien *db)
{
    for (int i = 0; i < db->jumlah - 1; i++)
    {
        for (int j = 0; j < db->jumlah - i - 1; j++)
        {
            if (db->pasien[j].data->id > db->pasien[j + 1].data->id)
            {
                Pasien temp = db->pasien[j];
                db->pasien[j] = db->pasien[j + 1];
                db->pasien[j + 1] = temp;
            }
        }
    }
}

void cariUser(DatabasePengguna *db, DatabasePasien *dp, Pengguna *currentUser, boolean *status_login)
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
        int index_cari = binarySearchIDUser(db, db->jumlah, ID);

        // Kondisi ketika rekaman dimana ID_cari = ID_aktual
        if (index_cari != -1)
        {
            DatabasePengguna dbDummy;
            copyDatabasePengguna(db, &dbDummy);
            sortingDatabasePengguna(&dbDummy);

            int index_cari = binarySearchIDUser(&dbDummy, dbDummy.jumlah, ID);

            if (index_cari != -1)
            {
                printf("+-----+----------------+------------+----------------------+\n");
                printf("| ID  | Nama           | Role       | Penyakit             |\n");
                printf("+-----+----------------+------------+----------------------+\n");
                printf("| %-3d | %-14s | %-10s | ",
                       dbDummy.pengguna[index_cari].id,
                       dbDummy.pengguna[index_cari].username,
                       dbDummy.pengguna[index_cari].role);
                if (strcmp(dbDummy.pengguna[index_cari].role, "pasien") == 0)
                {
                    int index_pasien = searchPasien(dp, dbDummy.pengguna[index_cari].username);
                    if (strlen(dp->pasien[index_pasien].riwayat_penyakit) == 0)
                    {
                        printf("%-20s |\n", "-");
                    }
                    else
                    {
                        printf("%-20s |\n", dp->pasien[index_pasien].riwayat_penyakit);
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
            printf("Masukkan nama Pengguna: ");
            char nama[100];
            scanf("%s", nama);

            int index_cari = caseInsensitiveChecker(&db, nama);

            if (index_cari != -1)
            {
                printf("Menampilkan pengguna dengan nama %s... \n", nama);
                printf("+-----+----------------+------------+----------------------+\n");
                printf("| ID  | Nama           | Role       | Penyakit             |\n");
                printf("+-----+----------------+------------+----------------------+\n");
                printf("| %-3d | %-14s | %-10s | ",
                       db->pengguna[index_cari].id,
                       db->pengguna[index_cari].username,
                       db->pengguna[index_cari].role);
                if (strcmp(db->pengguna[index_cari].role, "pasien") == 0)
                {
                    int index_pasien = searchPasien(dp, db->pengguna[index_cari].username);
                    if (strlen(dp->pasien[index_pasien].riwayat_penyakit) == 0)
                    {
                        printf("%-20s |\n", "-");
                    }
                    else
                    {
                        printf("%-20s |\n", dp->pasien[index_pasien].riwayat_penyakit);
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
                printf("Tidak ditemukan pengguna dengan nama %s\n", nama);
            }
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
        int index_cari = caseInsensitiveChecker(&db, nama);

        // Kondisi ketika ada rekaman dimana nama_cari = nama_rekaman
        if (index_cari != -1)
        {
            printf("Menampilkan pengguna dengan nama... %s\n", nama);
            printf("ID  | Nama           | Role       | Penyakit\n");
            printf("----------------------------------------------\n");
            printf("%d   | %s          | %s    | ", db->pengguna[index_cari].id, db->pengguna[index_cari].username, db->pengguna[index_cari].role);
            if (strcmp(db->pengguna[index_cari].role, "pasien") == 0)
            {
                int index_pasien = searchPasien(dp, db->pengguna[index_cari].username);
                if (strlen(dp->pasien[index_pasien].riwayat_penyakit) == 0)
                {
                    printf("-\n");
                }
                else
                {
                    printf("%s\n", dp->pasien[index_pasien].riwayat_penyakit);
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

void cariPasien(DatabasePasien *dp, Pengguna *current_user)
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

            DatabasePasien dbDummy;
            copyDatabasePasien(dp, &dbDummy);
            sortingDatabasePasien(&dbDummy);

            int indeks_cari = binarySearchIDPasien(&dbDummy, dbDummy.jumlah, ID);

            if (indeks_cari != -1)
            {
                printf("Menampilkan pengguna dengan nomor ID %d...\n", ID);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");
                printf("| %-3d | %-14s | ", dbDummy.pasien[indeks_cari].data->id, dbDummy.pasien[indeks_cari].data->username);
                if (strlen(dbDummy.pasien[indeks_cari].riwayat_penyakit) == 0)
                    printf("%-20s |\n", "-");
                else
                    printf("%-20s |\n", dbDummy.pasien[indeks_cari].riwayat_penyakit);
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

            int indeks_cari = searchPasien(dp, nama);

            if (indeks_cari != -1)
            {
                printf("Menampilkan pasien dengan nama %s ... \n", nama);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");
                printf("| %-3d | %-14s | ", dp->pasien[indeks_cari].data->id, dp->pasien[indeks_cari].data->username);
                if (strlen(dp->pasien[indeks_cari].riwayat_penyakit) == 0)
                    printf("%-20s |\n", "-");
                else
                    printf("%-20s |\n", dp->pasien[indeks_cari].riwayat_penyakit);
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

            if (pencarianPenyakit(dp, penyakit))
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
                    for (int i = 0; i < dp->jumlah; i++)
                    {
                        if (strcmp(dp->pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("| %-3d | %-14s | %-20s |\n", dp->pasien[i].data->id, dp->pasien[i].data->username,
                                   strlen(dp->pasien[i].riwayat_penyakit) ? dp->pasien[i].riwayat_penyakit : "-");
                        }
                    }
                }
                else if (basis_pengurutan == 1 && urutan_sort == 2)
                {
                    for (int i = dp->jumlah - 1; i >= 0; i--)
                    {
                        if (strcmp(dp->pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("| %-3d | %-14s | %-20s |\n", dp->pasien[i].data->id, dp->pasien[i].data->username,
                                   strlen(dp->pasien[i].riwayat_penyakit) ? dp->pasien[i].riwayat_penyakit : "-");
                        }
                    }
                }
                else if (basis_pengurutan == 2 && urutan_sort == 1)
                {
                    DatabasePasien databaseSementara;
                    createDatabasePasien(&databaseSementara);
                    databaseSementara.jumlah = dp->jumlah;
                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        databaseSementara.pasien = dp->pasien;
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
                    databaseSementara.jumlah = dp->jumlah;
                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        databaseSementara.pasien = dp->pasien;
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

void cariDokter(DatabaseDokter *dd, Pengguna *currentUser)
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

            DatabaseDokter dbDummy;
            copyDatabaseDokter(dd, &dbDummy);
            sortingDatabaseDokter(&dbDummy);
            int indexData = binarySearchIdDokter(&dbDummy, dbDummy.jumlah, ID);

            if (indexData != -1)
            {
                printf("Menampilkan Dokter dengan nomor ID %d...\n", ID);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");
                printf("| %-3d | %-14s | %-20s |\n", dbDummy.dokter[indexData].data->id, dbDummy.dokter[indexData].data->username, "-");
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
            for (int i = 0; i < dd->jumlah; i++)
            {
                if (strcmp(nama, dd->dokter[i].data->username) == 0)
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
                printf("| %-3d | %-14s | %-20s |\n", dd->dokter[indexCari].data->id, dd->dokter[indexCari].data->username, "-");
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
