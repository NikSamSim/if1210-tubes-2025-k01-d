/* File : file_Processing.h */
/* Berisi fungsi yang memproses seluruh data yang tersedia pada file-file eksternal dengan memanggil fungsi terkait */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"
#include "boolean.h"

/* Mengecek apakah folder dengan nama `nama_folder` ada di direktori saat ini */
/* Mengembalikan 1 jika folder ada, 0 jika tidak */
int doesFolderExist(const char *nama_folder)
{
    DIR *dir = opendir(nama_folder);
    if (dir)
    {
        closedir(dir);
        return 1;
    }
    return 0;
}

/* Membuat folder baru dengan nama `nama_folder` jika belum ada */
/* I.S. Folder dengan nama `nama_folder` mungkin belum ada */
/* F.S. Folder dengan nama `nama_folder` dibuat di direktori saat ini */
void makeFolder(const char *nama_folder)
{
    char perintah[MAX_CAPACITY];
    snprintf(perintah, sizeof(perintah), "mkdir %s", nama_folder);
    system(perintah);
}

/* Membaca semua data dari folder `nama_folder_buka` dan memuatnya ke struktur data program */
/* I.S. Struktur data mungkin kosong */
/* F.S. Semua data dari file dimuat ke dalam Denah, database pengguna, pasien, dokter, obat, penyakit, map obat-penyakit, dan manager */
void loadFiles(char *nama_folder_buka, Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabaseObat *dob, DatabasePenyakit *db_penyakit, MapObatPenyakit *m, Manager *manager)
{
    if (!doesFolderExist(nama_folder_buka))
    {
        printf("Folder '%s' tidak ditemukan.\n", nama_folder_buka);
        return;
    }

    loadUser(nama_folder_buka, db_pengguna, db_pasien, db_dokter, manager);
    loadObat(nama_folder_buka, dob);
    loadPenyakit(nama_folder_buka, db_penyakit);
    loadObatPenyakit(nama_folder_buka, dob, m);
    loadConfig(nama_folder_buka, d, db_dokter, db_pengguna, db_pasien, dob, m, db_penyakit);
}

/* Menyimpan seluruh data dari program ke dalam folder hasil penyimpanan */
/* I.S. Struktur data terisi oleh data program */
/* F.S. Data disimpan ke file-file sesuai format dalam folder tertentu */
void saveFiles(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *dob, MapObatPenyakit *map_obat_penyakit, Manager *manager)
{
    char nama_folder_tutup[MAX_CAPACITY];
    printf("Masukkan nama folder: ");
    scanf("%s", nama_folder_tutup);

    printf("Saving...\n");

    if (!doesFolderExist(nama_folder_tutup))
    {
        printf("Membuat folder data %s...\n", nama_folder_tutup);
        makeFolder(nama_folder_tutup);
    }

    saveUser(db_pengguna, db_pasien, db_dokter, nama_folder_tutup);
    savePenyakit(db_penyakit, nama_folder_tutup);
    saveObat(dob, nama_folder_tutup);
    saveObatPenyakit(map_obat_penyakit, nama_folder_tutup);
    saveConfig(d, db_pasien, nama_folder_tutup);

    loadFiles(nama_folder_tutup, d, db_pengguna, db_pasien, db_dokter, dob, db_penyakit, map_obat_penyakit, manager);
}

/* *** Pemrosesan file user.csv *** */

/* Membaca data pengguna (admin, pasien, dokter) dari folder `nama_folder_buka` */
/* I.S. Database pengguna, pasien, dokter, dan manager mungkin kosong */
/* F.S. File pengguna dibaca dan diisi ke masing-masing database */
void loadUser(char *nama_folder_buka, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Manager *manager)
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

    int count_user = 0;
    while (fgets(buffer, sizeof(buffer), file))
    {
        Pengguna p;
        memset(&p, 0, sizeof(Pengguna));

        int substring = 1, j = 0;
        char temp[MAX_CAPACITY];
        Pasien pas;
        int is_pasien = 0;
        int temp_aura = 0;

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
                else if (substring == 16)
                {
                    temp_aura = atoi(temp);
                }
                else
                {
                    if (strcmp(p.role, "pasien") == 0)
                    {
                        if (!is_pasien)
                        {
                            memset(&pas, 0, sizeof(Pasien));
                            pas.data = malloc(sizeof(Pengguna));
                            pas.data = &db_pengguna->pengguna[count_user];
                            ;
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

        if (strcmp(p.role, "manager") == 0)
        {
            p.banarich = randomNumber(2500, 5000);
        }
        else if (strcmp(p.role, "dokter") == 0)
        {
            p.banarich = randomNumber(200, 500);
        }
        else
        {
            p.banarich = randomNumber(30, 50);
        }

        addNewUser(db_pengguna, p);

        if (strcmp(p.role, "pasien") == 0)
        {
            addNewPasien(db_pasien, pas);
        }
        else if (strcmp(p.role, "dokter") == 0)
        {
            addNewDokter(db_dokter, &db_pengguna->pengguna[count_user], temp_aura);
        }
        else if (strcmp(p.role, "manager") == 0)
        {
            manager->data = &db_pengguna->pengguna[count_user];
        }

        count_user++;
    }

    fclose(file);
}

/* Menyimpan data pengguna (admin, pasien, dokter) ke folder `nama_folder_tutup` */
/* I.S. Database pengguna dan pasien telah terisi */
/* F.S. File pengguna ditulis di folder tujuan penyimpanan */
void saveUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, const char *nama_folder_tutup)
{
    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_tutup);
    FILE *file = fopen(path, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file user.csv.\n");
        return;
    }

    fprintf(file, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;trombosit;aura_dokter\n");

    int idx_pasien = 0;
    for (int i = 0; i < db_pengguna->jumlah; i++)
    {

        fprintf(file, "%d;%s;%s;%s", db_pengguna->pengguna[i].id, db_pengguna->pengguna[i].username, db_pengguna->pengguna[i].password, db_pengguna->pengguna[i].role);

        if (strcmp(db_pengguna->pengguna[i].role, "pasien") == 0)
        {
            if (idx_pasien != IDX_UNDEFF)
            {
                Pasien pasien = db_pasien->pasien[idx_pasien];
                fprintf(file, ";%s;%f;%d;%d;%d;%f;%d;%f;%d;%d;%d;\n",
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
            }
            idx_pasien++;
        }
        else if (strcmp(db_pengguna->pengguna[i].role, "dokter") == 0)
        {
            int idx_dokter = searchDokterById(db_dokter, db_pengguna->pengguna[i].id);
            if (idx_dokter != IDX_UNDEFF)
            {
                fprintf(file, ";;;;;;;;;;;;%d\n", db_dokter->dokter[idx_dokter].aura);
            }
        }
        else
        {
            fprintf(file, ";;;;;;;;;;;;\n");
        }
    }
    printf("Berhasil menyimpan data di folder data %s!\n", nama_folder_tutup);

    fclose(file);
}

/* ************ Pemrosesan file obat.csv ************ */

/* Membaca data obat dari file di folder `folder_name` dan memuatnya ke dalam database obat */
/* I.S. Database obat mungkin kosong */
/* F.S. Database obat terisi sesuai isi file */
void loadObat(const char *folder_name, DatabaseObat *db_pengguna)
{
    char filename[100];
    sprintf(filename, "%s/obat.csv", folder_name);
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    int baris = 0;

    while (fgets(line, sizeof(line), file))
    {
        if (baris == 0)
        {
            baris++;
            continue;
        } // skip header

        int i = 0, pos = 0, field = 0;
        char temp[128] = {0};
        Obat o = {0};

        while (1)
        {
            char c = line[i];

            if (c == ';' || c == '\n' || c == '\0')
            {
                temp[pos] = '\0';
                switch (field)
                {
                case 0:
                    o.id = atoi(temp);
                    break;
                case 1:
                    strncpy(o.nama, temp, sizeof(o.nama) - 1);
                    o.nama[sizeof(o.nama) - 1] = '\0';
                    break;
                }
                field++;
                pos = 0;
                memset(temp, 0, sizeof(temp));

                if (c == '\n' || c == '\0')
                    break;
            }
            else
            {
                if (pos < sizeof(temp) - 1)
                {
                    temp[pos++] = c;
                }
            }
            i++;
        }

        if (db_pengguna->jumlah < 100)
        {
            db_pengguna->data[db_pengguna->jumlah++] = o;
        }
        else
        {
            printf("Database obat penuh!\n");
            break;
        }

        baris++;
    }

    fclose(file);
}

/* Menyimpan data obat ke dalam file di folder `nama_folder_tutup` */
/* I.S. Database obat telah terisi */
/* F.S. Data obat tersimpan ke file dalam folder tujuan */
void saveObat(DatabaseObat *dob, const char *nama_folder_tutup)
{
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/obat.csv", nama_folder_tutup);
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file obat.csv\n");
        return;
    }

    fprintf(file, "obat_id;nama_obat\n");

    for (int i = 0; i < dob->jumlah; i++)
    {
        fprintf(file, "%d;%s", dob->data[i].id, dob->data[i].nama);
    }

    fclose(file);
}

/* ************ Pemrosesan file penyakit.csv ************ */

/* Membaca data penyakit dari file di folder `folder_name` dan memuatnya ke dalam database penyakit */
/* I.S. Database penyakit mungkin kosong */
/* F.S. Database penyakit terisi sesuai isi file */
void loadPenyakit(const char *folder_name, DatabasePenyakit *db_pengguna)
{
    char filename[100];
    sprintf(filename, "%s/penyakit.csv", folder_name);
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char buffer[100];
    int buf_idx = 0;
    int ch;
    int col = 0;
    Penyakit p;

    db_pengguna->jumlah = 0;

    // Lewati header baris pertama
    while ((ch = fgetc(file)) != EOF && ch != '\n')
        ;

    while ((ch = fgetc(file)) != EOF)
    {
        if (ch == ';' || ch == '\n')
        {
            buffer[buf_idx] = '\0';
            switch (col)
            {
            case 0:
                p.id_penyakit = atoi(buffer);
                break;
            case 1:
                strncpy(p.nama_penyakit, buffer, sizeof(p.nama_penyakit));
                p.nama_penyakit[sizeof(p.nama_penyakit) - 1] = '\0';
                break;
            case 2:
                p.suhu_tubuh_min = atof(buffer);
                break;
            case 3:
                p.suhu_tubuh_max = atof(buffer);
                break;
            case 4:
                p.tekanan_darah_sistolik_min = atoi(buffer);
                break;
            case 5:
                p.tekanan_darah_sistolik_max = atoi(buffer);
                break;
            case 6:
                p.tekanan_darah_diastolik_min = atoi(buffer);
                break;
            case 7:
                p.tekanan_darah_diastolik_max = atoi(buffer);
                break;
            case 8:
                p.detak_jantung_min = atoi(buffer);
                break;
            case 9:
                p.detak_jantung_max = atoi(buffer);
                break;
            case 10:
                p.saturasi_oksigen_min = atof(buffer);
                break;
            case 11:
                p.saturasi_oksigen_max = atof(buffer);
                break;
            case 12:
                p.kadar_gula_darah_min = atof(buffer);
                break;
            case 13:
                p.kadar_gula_darah_max = atof(buffer);
                break;
            case 14:
                p.berat_badan_min = atof(buffer);
                break;
            case 15:
                p.berat_badan_max = atof(buffer);
                break;
            case 16:
                p.tinggi_badan_min = atoi(buffer);
                break;
            case 17:
                p.tinggi_badan_max = atoi(buffer);
                break;
            case 18:
                p.kadar_kolesterol_min = atoi(buffer);
                break;
            case 19:
                p.kadar_kolesterol_max = atoi(buffer);
                break;
            case 20:
                p.trombosit_min = atoi(buffer);
                break;
            case 21:
                p.trombosit_max = atoi(buffer);
                break;
            }

            buf_idx = 0;
            col++;

            if (ch == '\n')
            {
                if (db_pengguna->jumlah < MAX_CAPACITY)
                {
                    db_pengguna->data[db_pengguna->jumlah++] = p;
                }
                col = 0;
            }
        }
        else
        {
            if (buf_idx < sizeof(buffer) - 1)
            {
                buffer[buf_idx++] = ch;
            }
        }
    }

    // Simpan baris terakhir jika tidak diakhiri newline
    if (buf_idx > 0 && col == 22)
    {
        buffer[buf_idx] = '\0';
        p.trombosit_max = atoi(buffer);
        if (db_pengguna->jumlah < MAX_CAPACITY)
        {
            db_pengguna->data[db_pengguna->jumlah++] = p;
        }
    }

    fclose(file);
}

/* Menulis seluruh isi DatabasePenyakit ke dalam file eksternal .csv */
/* I.S. DatabasePenyakit terdefinisi dan berisi data penyakit */
/* F.S. File .csv berisi representasi data dari DatabasePenyakit tersimpan */
void savePenyakit(DatabasePenyakit *db_penyakit, const char *nama_folder_tutup)
{
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/penyakit.csv", nama_folder_tutup);
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        printf("Gagal membuka file %s untuk ditulis.\n", filename);
        return;
    }

    fprintf(fp,
            "id;nama_penyakit;suhu_tubuh_min;suhu_tubuh_max;"
            "tekanan_darah_sistolik_min;tekanan_darah_sistolik_max;"
            "tekanan_darah_diastolik_min;tekanan_darah_diastolik_max;"
            "detak_jantung_min;detak_jantung_max;"
            "saturasi_oksigen_min;saturasi_oksigen_max;"
            "kadar_gula_darah_min;kadar_gula_darah_max;"
            "berat_badan_min;berat_badan_max;"
            "tinggi_badan_min;tinggi_badan_max;"
            "kadar_kolesterol_min;kadar_kolesterol_max;"
            "trombosit_min;trombosit_max\n");

    for (int i = 0; i < db_penyakit->jumlah; i++)
    {
        Penyakit *p = &db_penyakit->data[i];
        fprintf(fp,
                "%d;%s;%.1f;%.1f;%d;%d;%d;%d;%d;%d;%.1f;%.1f;%.1f;%.1f;%.1f;%.1f;%d;%d;%d;%d;%d;%d\n",
                p->id_penyakit,
                p->nama_penyakit,
                p->suhu_tubuh_min,
                p->suhu_tubuh_max,
                p->tekanan_darah_sistolik_min,
                p->tekanan_darah_sistolik_max,
                p->tekanan_darah_diastolik_min,
                p->tekanan_darah_diastolik_max,
                p->detak_jantung_min,
                p->detak_jantung_max,
                p->saturasi_oksigen_min,
                p->saturasi_oksigen_max,
                p->kadar_gula_darah_min,
                p->kadar_gula_darah_max,
                p->berat_badan_min,
                p->berat_badan_max,
                p->tinggi_badan_min,
                p->tinggi_badan_max,
                p->kadar_kolesterol_min,
                p->kadar_kolesterol_max,
                p->trombosit_min,
                p->trombosit_max);
    }
    fclose(fp);
}

/* ************ Pemrosesan file obat_penyakit.csv ************ */

/* Membaca file eksternal .csv dan menghubungkan obat dengan penyakit sesuai file */
/* I.S. file .csv berisi data relasi obat-penyakit tersedia dan valid */
/* F.S. Relasi antara penyakit dan obat dalam DatabasePenyakit terisi */
void loadObatPenyakit(char *folder_name, DatabaseObat *db_penggunaO, MapObatPenyakit *map_obat_penyakit)
{
    char filename[100];
    sprintf(filename, "%s/obat_penyakit.csv", folder_name);
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    int isHeader = 1;

    while (fgets(line, sizeof(line), fp))
    {
        if (isHeader)
        {
            isHeader = 0;
            continue;
        }

        int fields[3] = {0, 0, 0};
        int fieldIndex = 0;
        int currentNumber = 0;
        int i = 0;

        while (line[i] != '\0' && line[i] != '\n')
        {
            if (line[i] >= '0' && line[i] <= '9')
            {
                currentNumber = currentNumber * 10 + (line[i] - '0');
            }
            else if (line[i] == ';')
            {
                if (fieldIndex < 3)
                {
                    fields[fieldIndex++] = currentNumber;
                }
                currentNumber = 0;
            }
            i++;
        }
        if (fieldIndex < 3)
            fields[fieldIndex] = currentNumber;

        int obat_id = fields[0];
        int penyakit_id = fields[1];
        int urutan_minum = fields[2];

        Obat obat = getObatById(db_penggunaO, obat_id);

        int idx = searchPenyakitDiMapById(map_obat_penyakit, penyakit_id);
        if (idx == IDX_UNDEFF)
        {
            idx = map_obat_penyakit->nEff;
            if (idx >= MAX_MAP)
            {
                printf("MapObatPenyakit penuh!\n");
                break;
            }
            map_obat_penyakit->data[idx].id_penyakit = penyakit_id;
            createListObat(&map_obat_penyakit->data[idx].list_obat);
            map_obat_penyakit->nEff++;
        }

        ListObat *list = &map_obat_penyakit->data[idx].list_obat;

        if (list->jumlah == 0)
        {
            insertLastListObat(list, &obat);
        }
        else
        {
            int insertPos = urutan_minum - 1;

            if (insertPos > list->jumlah)
                insertPos = list->jumlah;

            insertAtListObat(list, &obat, insertPos);
        }
    }

    fclose(fp);
}

/* Menulis semua relasi penyakit-obat dari DatabasePenyakit ke dalam file eksternal */
/* I.S. DatabasePenyakit berisi relasi antara obat dan penyakit */
/* F.S. File .csv berisi representasi relasi tersebut tersimpan */
void saveObatPenyakit(MapObatPenyakit *map_obat_penyakit, const char *nama_folder_tutup)
{
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/obat_penyakit.csv", nama_folder_tutup);
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        printf("Gagal membuka file %s untuk ditulis.\n", filename);
        return;
    }

    fprintf(fp, "obat_id;penyakit_id;urutan_minum\n");

    for (int i = 0; i < map_obat_penyakit->nEff; i++)
    {
        MapEntry *entry = &map_obat_penyakit->data[i];
        for (int j = 0; j < entry->list_obat.jumlah; j++)
        {
            Obat *o = &entry->list_obat.data[j];
            int urutan = j + 1;
            fprintf(fp, "%d;%d;%d\n", o->id, entry->id_penyakit, urutan);
        }
    }
    fclose(fp);
}

/* Helper */
/* Menghasilkan angka yang tercantum di Config */
int ambilAngka(const char *str, int *index)
{
    int result = 0;
    while (str[*index] == ' ' || str[*index] == '\n')
        (*index)++;

    while (str[*index] >= '0' && str[*index] <= '9')
    {
        result = result * 10 + (str[*index] - '0');
        (*index)++;
    }

    return result;
}

/* Membaca file config.txt dan mengisi struktur Denah berdasarkan isi file */
/* I.S. file config.txt tersedia dan berisi konfigurasi denah rumah sakit */
/* F.S. Denah terisi sesuai dengan informasi dari file */
void loadConfig(const char *folderPath, Denah *d, DatabaseDokter *db_dokter, DatabasePengguna *dbUser, DatabasePasien *db_pasien, DatabaseObat *db_obat, MapObatPenyakit *m, DatabasePenyakit *dpy)
{
    char config_file_name[150];
    sprintf(config_file_name, "%s/config.txt", folderPath);

    FILE *fp = fopen(config_file_name, "r");
    if (!fp)
    {
        printf("Gagal membuka file konfigurasi.\n");
        exit(1);
    }

    char line[256];
    int idx;

    // Memproses ukuran denah
    fgets(line, sizeof(line), fp);
    idx = 0;
    d->baris = ambilAngka(line, &idx);
    d->kolom = ambilAngka(line, &idx);

    // Memproses kapasitas tiap ruangan dan antrian
    fgets(line, sizeof(line), fp);
    idx = 0;
    d->kapasitas_ruangan = ambilAngka(line, &idx);
    d->kapasitas_antrian = ambilAngka(line, &idx);

    int total = d->baris * d->kolom;

    d->grid = malloc(sizeof(Ruangan *) * d->baris);
    for (int i = 0; i < d->baris; i++)
    {
        d->grid[i] = malloc(sizeof(Ruangan) * d->kolom);
    }

    for (int i = 0; i < total; i++)
    {
        int x = i / d->kolom;
        int y = i % d->kolom;

        d->grid[x][y].dokter = NULL;
        d->grid[x][y].pasien.size = 0;

        createQueue(&d->grid[x][y].antrian);
        createQueue(&d->grid[x][y].pasien);

        if (fgets(line, sizeof(line), fp) == NULL)
        {
            printf("Baris data untuk ruangan ke-%d hilang!\n", i + 1);
            break;
        }

        idx = 0;
        int dokterId = ambilAngka(line, &idx);

        if (dokterId != 0)
        {
            for (int j = 0; j < db_dokter->jumlah; j++)
            {
                if (db_dokter->dokter[j].data->id == dokterId)
                {
                    d->grid[x][y].dokter = &db_dokter->dokter[j];
                    db_dokter->dokter[j].ruang = i;
                    break;
                }
            }
        }

        // ambil pasien dalam ruangan
        int count = 0;
        while (count < d->kapasitas_ruangan && line[idx] != '\0')
        {
            int id_pasien_ruangan = ambilAngka(line, &idx);

            if (id_pasien_ruangan == 0)
                break;

            int idx_pasien = searchPasienById(db_pasien, id_pasien_ruangan);
            if (idx_pasien == IDX_UNDEFF)
            {
                printf("Pasien dengan ID %d tidak ditemukan.\n", id_pasien_ruangan);
            }
            db_pasien->pasien[idx_pasien].status_checkup = 1;
            enqueue(&d->grid[x][y].pasien, id_pasien_ruangan);
            count++;
        }
        d->grid[x][y].pasien.size = count;

        // ambil pasien di antrian
        count = 0;
        while (count < d->kapasitas_antrian && line[idx] != '\0')
        {
            int id_pasien_antrian = ambilAngka(line, &idx);
            if (id_pasien_antrian == 0)
                break;

            int idx_pasien = searchPasienById(db_pasien, id_pasien_antrian);
            if (idx_pasien == IDX_UNDEFF)
            {
                printf("Pasien dengan ID %d tidak ditemukan.\n", id_pasien_antrian);
            }
            db_pasien->pasien[id_pasien_antrian].status_checkup = 1;
            enqueue(&d->grid[x][y].antrian, id_pasien_antrian);
            count++;
        }
        d->grid[x][y].antrian.size = count;
    }

    // Memproses pasien yang punya obat
    int jumlahPasien = 0;
    if (fgets(line, sizeof(line), fp))
    {
        idx = 0;
        jumlahPasien = ambilAngka(line, &idx);
    }

    // Memproses inventory pasien
    for (int i = 0; i < jumlahPasien; i++)
    {
        if (fgets(line, sizeof(line), fp))
        {
            idx = 0;
            int count = 0;
            int indeks_pasien;
            while (line[idx] != '0' && count < MAX_CAPACITY)
            {
                if (idx == 0)
                {
                    int id_pasien = ambilAngka(line, &idx);
                    indeks_pasien = searchPasienById(db_pasien, id_pasien);
                }
                else
                {
                    int id_obat = ambilAngka(line, &idx);
                    if (id_obat == 0)
                        break;

                    Obat obat = getObatById(db_obat, id_obat);
                    insertLastListObat(&db_pasien->pasien[indeks_pasien].inventory, &obat);

                    count++;
                }
                idx++;
            }
        }
    }

    // Memproses jumlah pasien yang sudah sempat memakan obatnya dan obatnya berada di perut pasien
    int jumlahPasienStack = 0;
    if (fgets(line, sizeof(line), fp))
    {
        idx = 0;
        jumlahPasienStack = ambilAngka(line, &idx);
    }

    // Memproses tiap stack perut pasien
    for (int i = 0; i < jumlahPasienStack; i++)
    {
        if (fgets(line, sizeof(line), fp))
        {
            idx = 0;
            int id_pasien = ambilAngka(line, &idx);
            int count = 0;

            int indeks_pasien = searchPasienById(db_pasien, id_pasien);

            if (indeks_pasien == IDX_UNDEFF)
            {
                printf("Pasien dengan ID %d tidak ditemukan", id_pasien);
            }
            else
            {
                Pasien *current_pasien = &db_pasien->pasien[indeks_pasien];

                // Memproses obat yang diminum pasien
                Stack s_obat_diminum;
                createStack(&s_obat_diminum);
                while (line[idx] != '\0' && count < MAX_CAPACITY)
                {
                    int obatId = ambilAngka(line, &idx);
                    if (obatId == 0)
                        break;

                    int indeks_obat = searchObat(db_obat, obatId);
                    if (indeks_obat == IDX_UNDEFF)
                    {
                        printf("Obat dengan ID %d tidak ditemukan.\n", obatId);
                    }
                    else
                    {
                        Obat obat_diminum = db_obat->data[indeks_obat];
                        push(&s_obat_diminum, obat_diminum);
                    }
                }
                reverseStack(&s_obat_diminum);
                copyStack(s_obat_diminum, &db_pasien->pasien[indeks_pasien].perut);
                reverseStack(&s_obat_diminum);

                int id_penyakit = searchPenyakitByNama(dpy, current_pasien->riwayat_penyakit);
                int idx_penyakit_pasien = searchIndeksPenyakitdiMap(m, id_penyakit);

                ListObat obat_dokter = m->data[idx_penyakit_pasien].list_obat;
                Stack s_inventory;
                createStack(&s_inventory);
                listToStack(&obat_dokter, &s_inventory);

                int kesalahan = compareStack(&s_obat_diminum, &s_inventory);

                current_pasien->nyawa -= kesalahan;
                if (db_pasien->pasien[indeks_pasien].nyawa <= 0)
                {
                    printf("Pasien dengan ID %d tidak memiliki nyawa yang cukup! Pasien dikeluarkan dari rumah sakit.\n", current_pasien->data->id);
                    deletePasien(d, dbUser, db_pasien, current_pasien, indeks_pasien);
                }
            }
        }
    }

    fclose(fp);
}

/* Menulis informasi dari Denah ke dalam file config.txt */
/* I.S. Struktur Denah terdefinisi dan berisi informasi konfigurasi */
/* F.S. File config.txt berisi representasi konfigurasi dari Denah */
void saveConfig(Denah *d, DatabasePasien *db_pasien, char *nama_folder_tutup)
{
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/config.txt", nama_folder_tutup);
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        printf("Gagal membuka file %s untuk ditulis.\n", filename);
        return;
    }

    fprintf(fp, "%d %d\n", d->baris, d->kolom);
    fprintf(fp, "%d %d\n", d->kapasitas_ruangan, d->kapasitas_antrian);

    for (int i = 0; i < d->baris; i++)
    {
        for (int j = 0; j < d->kolom; j++)
        {
            if (d->grid[i][j].dokter != NULL)
            {
                fprintf(fp, "%d ", d->grid[i][j].dokter->data->id);
                if (isQueueEmpty(&d->grid[i][j].pasien) && isQueueEmpty(&d->grid[i][j].antrian))
                {
                    fprintf(fp, "0");
                }
                else
                {
                    if (isQueueEmpty(&d->grid[i][j].pasien))
                    {
                        fprintf(fp, "0 ");
                    }
                    else
                    {
                        while (!isQueueEmpty(&d->grid[i][j].pasien))
                        {
                            int id_pasien = dequeue(&d->grid[i][j].pasien);
                            fprintf(fp, "%d ", id_pasien);
                        }
                    }

                    if (isQueueEmpty(&d->grid[i][j].antrian))
                    {
                        fprintf(fp, "0 ");
                    }
                    else
                    {
                        while (!isQueueEmpty(&d->grid[i][j].antrian))
                        {
                            int id_pasien = dequeue(&d->grid[i][j].antrian);
                            fprintf(fp, "%d ", id_pasien);
                        }
                    }
                }
            }
            else
            {
                fprintf(fp, "0 ");
            }

            fprintf(fp, "\n");
        }
    }

    int count_inventory_terisi = 0;
    int count_minum_obat = 0;
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (!isListObatEmpty(&db_pasien->pasien[i].inventory))
        {
            count_inventory_terisi++;
        }

        if (!isStackEmpty(&db_pasien->pasien[i].perut))
        {
            count_minum_obat++;
        }
    }

    fprintf(fp, "%d\n", count_inventory_terisi);
    if (count_inventory_terisi > 0)
    {
        for (int i = 0; i < db_pasien->jumlah; i++)
        {
            if (!isListObatEmpty(&db_pasien->pasien[i].inventory))
            {
                fprintf(fp, "%d ", db_pasien->pasien[i].data->id);
                for (int j = 0; j < db_pasien->pasien[i].inventory.jumlah; j++)
                {
                    fprintf(fp, "%d ", db_pasien->pasien[i].inventory.data[j].id);
                }
                fprintf(fp, "\n");
            }
        }
    }

    fprintf(fp, "%d\n", count_minum_obat);
    if (count_minum_obat > 0)
    {
        for (int i = 0; i < db_pasien->jumlah; i++)
        {
            if (!isStackEmpty(&db_pasien->pasien[i].perut))
            {
                fprintf(fp, "%d ", db_pasien->pasien[i].data->id);

                ListObat list_obat_pasien;
                createListObat(&list_obat_pasien);

                Stack s_copy;
                createStack(&s_copy);
                copyStack(db_pasien->pasien[i].perut, &s_copy);
                reverseStack(&s_copy);
                stacktoList(&s_copy, &list_obat_pasien);

                for (int j = 0; j < list_obat_pasien.jumlah; j++)
                {
                    fprintf(fp, "%d ", list_obat_pasien.data[j].id);
                }
                fprintf(fp, "\n");
            }
        }
    }

    fclose(fp);
}
