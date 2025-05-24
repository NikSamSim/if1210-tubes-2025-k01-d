#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void parse_csv_field(char *dest, FILE *fp, char delimiter)
{
    int i = 0;
    char c;
    while ((c = fgetc(fp)) != delimiter && c != '\n' && c != EOF)
    {
        dest[i++] = c;
    }
    dest[i] = '\0';
}

void loadObat(const char *folder_name, DatabaseObat *db)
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

        if (db->jumlah < 100)
        {
            db->data[db->jumlah++] = o;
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

void loadPenyakit(const char *folder_name, DatabasePenyakit *db)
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

    db->jumlah = 0;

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
                if (db->jumlah < MAX_CAPACITY)
                {
                    db->data[db->jumlah++] = p;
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
        if (db->jumlah < MAX_CAPACITY)
        {
            db->data[db->jumlah++] = p;
        }
    }

    fclose(file);
}

Obat getObatById(DatabaseObat *db, int id)
{
    for (int i = 0; i < db->jumlah; i++)
    {
        if (db->data[i].id == id)
        {
            return db->data[i];
        }
    }
    // Jika tidak ditemukan, kembalikan nama "N/A"
    Obat kosong = {id, "N/A"};
    return kosong;
}
int findMapEntryIndex(MapObatPenyakit *map, int id_penyakit)
{
    for (int i = 0; i < map->nEff; i++)
    {
        if (map->data[i].id_penyakit == id_penyakit)
        {
            return i;
        }
    }
    return -1;
}

void loadObatPenyakit(char *folder_name, DatabaseObat *dbO, MapObatPenyakit *dbOP)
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

        Obat obat = getObatById(dbO, obat_id);

        int idx = findMapEntryIndex(dbOP, penyakit_id);
        if (idx == -1)
        {
            idx = dbOP->nEff;
            if (idx >= MAX_MAP)
            {
                printf("MapObatPenyakit penuh!\n");
                break;
            }
            dbOP->data[idx].id_penyakit = penyakit_id;
            createListObat(&dbOP->data[idx].list_obat);
            dbOP->nEff++;
        }

        ListObat *list = &dbOP->data[idx].list_obat;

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

void printObat(DatabaseObat db)
{
    printf("\n");
    printf("=========== DAFTAR OBAT ===========\n");
    printf("| %-5s | %-20s |\n", "ID", "Nama Obat");
    printf("------------------------------------\n");
    for (int i = 0; i < db.jumlah; i++)
    {
        printf("| %-5d | %-4s |\n", db.data[i].id, db.data[i].nama);
    }
    printf("------------------------------------\n\n");
}

void printPenyakit(DatabasePenyakit db)
{
    printf("\n");
    printf("=========== DAFTAR PENYAKIT ===========\n");
    printf("| ID | Nama Penyakit       | Suhu (°C)     | Sistolik (mmHg) |\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < db.jumlah; i++)
    {
        printf("| %-2d | %-20s | %.1f - %.1f | %3d - %3d        |\n",
               db.data[i].id_penyakit,
               db.data[i].nama_penyakit,
               db.data[i].suhu_tubuh_min,
               db.data[i].suhu_tubuh_max,
               db.data[i].tekanan_darah_sistolik_min,
               db.data[i].tekanan_darah_sistolik_max);
    }
    printf("---------------------------------------------------------------\n");
}

void printMapObatPenyakit(MapObatPenyakit *map)
{
    printf("\n=== Data Obat Penyakit ===\n");
    for (int i = 0; i < map->nEff; i++)
    {
        MapEntry *entry = &map->data[i];
        printf("Penyakit ID: %d\n", entry->id_penyakit);
        printf("Daftar Obat (urutan minum):\n");
        for (int j = 0; j < entry->list_obat.jumlah; j++)
        {
            Obat *o = &entry->list_obat.data[j];
            printf("  Urutan %d: Obat ID %d, Nama: %s\n", j + 1, o->id, o->nama);
        }
        printf("\n");
    }
}

void initDatabaseObat(DatabaseObat *db)
{
    db->data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void initDatabasePenyakit(DatabasePenyakit *db)
{
    db->data = (Penyakit *)malloc(sizeof(Penyakit) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void initMapObatPenyakit(MapObatPenyakit *m)
{
    m->nEff = 0;
    for (int i = 0; i < MAX_MAP; i++)
    {
        m->data[i].id_penyakit = IDX_UNDEFF;
        m->data[i].list_obat.data = (Obat *)malloc(sizeof(Obat) * MAX_LIST);
        m->data[i].list_obat.jumlah = 0;
        m->data[i].list_obat.kapasitas = MAX_LIST;
    }
}

void freeDatabaseObat(DatabaseObat *db)
{
    db->data = NULL;
    db->jumlah = 0;
    db->kapasitas = 0;
}

void freeDatabasePenyakit(DatabasePenyakit *db)
{
    db->data = NULL;
    db->jumlah = 0;
    db->kapasitas = 0;
}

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

void savePenyakit(DatabasePenyakit *dpy, const char *nama_folder_tutup)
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

    for (int i = 0; i < dpy->jumlah; i++)
    {
        Penyakit *p = &dpy->data[i];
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

void savePenyakitObat(MapObatPenyakit *dbOP, const char *nama_folder_tutup)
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

    for (int i = 0; i < dbOP->nEff; i++)
    {
        MapEntry *entry = &dbOP->data[i];
        for (int j = 0; j < entry->list_obat.jumlah; j++)
        {
            Obat *o = &entry->list_obat.data[j];
            int urutan = j + 1;
            fprintf(fp, "%d;%d;%d\n", o->id, entry->id_penyakit, urutan);
        }
    }
    fclose(fp);
}