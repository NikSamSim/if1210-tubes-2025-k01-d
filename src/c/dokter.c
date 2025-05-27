#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createDatabaseDokter(DatabaseDokter *dd)
{
    dd->dokter = (Dokter *)malloc(sizeof(Dokter) * MAX_CAPACITY);
    dd->jumlah = 0;
    dd->kapasitas = MAX_CAPACITY;
}

void addNewDokter(DatabaseDokter *dd, Pengguna p)
{
    if (dd->jumlah >= dd->kapasitas)
    {
        dd->kapasitas *= 2;
        Dokter *slot_baru = realloc(dd->dokter, sizeof(Dokter) * dd->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        dd->dokter = slot_baru;
    }

    Dokter dokter_baru;
    dokter_baru.data = malloc(sizeof(Pengguna));

    if (dokter_baru.data == NULL)
    {
        fprintf(stderr, "Gagal malloc untuk dokter_baru.data\n");
        exit(EXIT_FAILURE);
    }
    *(dokter_baru.data) = p;
    dokter_baru.ruang = IDX_UNDEFF;
    dokter_baru.aura = 0;
    int biaya = randomNumber(3, 10);
    dokter_baru.biaya = biaya;
    dd->dokter[dd->jumlah++] = dokter_baru;
}

int searchDokterByUsername(DatabaseDokter *dd, const char *username)
{
    for (int i = 0; i < dd->jumlah; i++)
    {
        if (strcmp(dd->dokter[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

int searchDokterByiD(DatabaseDokter *db_dokter, int *id_dokter)
{
    for (int i = 0; i < db_dokter->jumlah; i++)
    {
        if (&db_dokter->dokter[i].data->id == id_dokter)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

void freeDatabaseDokter(DatabaseDokter *dd)
{
    free(dd->dokter);
    dd->dokter = NULL;
    dd->jumlah = 0;
    dd->kapasitas = 0;
}

void tambahDokter(DatabasePengguna *db, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login)
{
    if (!(*status_login))
    {
        printf("Maaf, Anda belum login!\n");
    }
    else if (strcmp(current_user->role, "manager") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
    }
    else
    {
        char username[MAX_CAPACITY];
        char password[MAX_CAPACITY];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        int found = caseInsensitiveChecker(&db, username);
        if (found != -1)
        {
            printf("Mohon maaf, Anda tidak dapat menambahkan Dokter dengan username %s karena username telah digunakan!\n", username);
        }
        else
        {
            Pengguna p;
            memset(&p, 0, sizeof(Pengguna));
            p.id = db->jumlah + 1;
            strcpy(p.username, username);
            strcpy(p.password, password);
            strcpy(p.role, "dokter");
            addNewUser(db, p);

            addNewDokter(dd, p);
            printf("\nDokter %s berhasil ditambahkan!\n", username);
        }
    }
}

int ruanganDokter(DatabaseDokter *dd, int i)
{
    return dd->dokter[i].ruang;
}

char *ruanganDokterStr(Denah *d, DatabaseDokter *dd, int i)
{
    static char ruanganStr[20];
    int ruang = ruanganDokter(dd, i);
    if (ruang == -1)
    {
        strcpy(ruanganStr, "-");
    }
    else
    {
        int row = ruang / d->kolom;
        int col = ruang % d->kolom;
        sprintf(ruanganStr, "%c%d", 'A' + row, col + 1);
    }
    return ruanganStr;
}

char *dokterDiRuangan(Denah *d, int row, int col)
{
    return d->grid[row][col].dokter->data->username;
}

boolean isRuanganKosong(Denah *d, int row, int col)
{
    return (d->grid[row][col].dokter == NULL);
}

boolean isRuanganDitempatiDokterLain(Denah *d, int row, int col, const char *username)
{
    if (d->grid[row][col].dokter == NULL)
    {
        return FALSE;
    }
    return (strcmp(d->grid[row][col].dokter->data->username, username) != 0);
}

void assignDokter(Denah *d, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login)
{
    if (!(*status_login))
    {
        printf("Maaf, Anda belum login!\n");
    }
    else if (strcmp(current_user->role, "manager") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
    }
    else
    {
        char username[MAX_CAPACITY];
        char ruanganStr[10];
        while (getchar() != '\n')
            ;
        printf("Username: ");
        scanf("%s", username);
        printf("Ruangan: ");
        scanf("%s", ruanganStr);

        printf("\n");

        int row = ruanganStr[0] - 'A';
        int col = atoi(&ruanganStr[1]) - 1;

        if (row < 0 || row >= d->baris || col < 0 || col >= d->kolom)
        {
            printf("Ruangan tidak valid!\n");
            return;
        }

        int found = searchDokterByUsername(dd, username);
        if (found == -1)
        {
            printf("Tidak ada dokter dengan username %s!\n", username);
        }
        else
        {
            if (ruanganDokter(dd, found) != -1)
            {
                printf("Dokter %s sudah menempati ruangan %s!\n", username, ruanganDokterStr(d, dd, found));
                if (isRuanganDitempatiDokterLain(d, row, col, username))
                {
                    printf("Ruangan %s juga sudah ditempati dokter %s!\n", ruanganStr, dokterDiRuangan(d, row, col));
                }
            }
            else
            {
                if (!isRuanganKosong(d, row, col))
                {
                    printf("Dokter %s sudah menempati ruangan %s!\n", dokterDiRuangan(d, row, col), ruanganStr);
                    printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
                }
                else
                {
                    d->grid[row][col].dokter = &dd->dokter[found];
                    dd->dokter[found].ruang = row * d->kolom + col;
                    printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, ruanganStr);
                }
            }
        }
    }
}

void ngobatin(Pengguna *current_user, Denah *denahRumahSakit, DatabaseDokter dd, DatabasePenyakit *dpy, DatabasePasien *dp, MapObatPenyakit *m)
{
    if (strcmp(current_user->role, "dokter") == 0)
    {
        printf("Dokter sedang mengobati pasien!\n");

        // 1. Check if the current user is a doctor
        if (strcmp(current_user->role, "dokter") != 0)
        {
            printf("Akses ditolak: Anda bukan dokter.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        // 2. Find the room where the doctor is located
        int doctorRoomRow = -1;
        int doctorRoomCol = -1;

        // Find the doctor's specific 'Dokter' struct to get their room ID
        Dokter *dokterInfo = NULL;
        for (int i = 0; i < dd.jumlah; i++)
        {
            if (dd.dokter[i].data->id == current_user->id)
            {
                dokterInfo = &dd.dokter[i];
                break;
            }
        }

        if (dokterInfo == NULL)
        {
            printf("Error: Data dokter tidak ditemukan.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        // Now find the room in the denah grid using the room ID from  dokterInfo
        int foundRoom = 0;
        for (int r = 0; r < denahRumahSakit->baris; r++)
        {
            for (int c = 0; c < denahRumahSakit->kolom; c++)
            {
                // Check if this room has a doctor assigned and if it's the current doctor
                if (denahRumahSakit->grid[r][c].dokter != NULL &&
                    denahRumahSakit->grid[r][c].dokter->data->id == current_user->id)
                {
                    doctorRoomRow = r;
                    doctorRoomCol = c;
                    foundRoom = 1;
                    break;
                }
            }
            if (foundRoom)
                break;
        }

        if (!foundRoom)
        {
            printf("Dokter tidak berada di ruangan manapun.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        Ruangan *currentRoom = &denahRumahSakit->grid[doctorRoomRow][doctorRoomCol];

        // 3. Treat patients in the 'pasien' queue
        if (isQueueEmpty(&currentRoom->pasien))
        {
            printf("Tidak ada pasien yang sedang diobati di ruangan ini.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        // Get the patient at the front of the 'pasien' queue
        int patientId = currentRoom->pasien.idxHead->infoint;
        Pasien *patientdata;

        if (patientId != IDX_UNDEFF)
        {
            for (int i = 0; i < dp->jumlah; i++)
            {
                if (dp->pasien[i].data->id == patientId)
                {
                    patientdata = &dp->pasien[i];
                    printf("Nama Pasien : %s\n", dp->pasien[i].data->username);
                }
            }
        }

        int indeks_penyakit = searchPenyakitByNama(dpy, patientdata->riwayat_penyakit);
        if (indeks_penyakit != IDX_UNDEFF)
        {
            char namaPenyakit[100];
            strcpy(namaPenyakit, dpy->data[indeks_penyakit].nama_penyakit);
            int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, dpy->data[indeks_penyakit].id_penyakit);
            if (indeks_penyakit_map != IDX_UNDEFF)
            {
                printf("Pasien memiliki penyakit %s\n", namaPenyakit);
                printf("Obat yang harus diberikan:\n");
                for (int j = 0; j < m->data[indeks_penyakit_map].list_obat.jumlah; j++)
                {
                    printf("%d. %s\n", j + 1, m->data[indeks_penyakit_map].list_obat.data[j].nama);
                }
                patientdata->inventory = m->data[indeks_penyakit_map].list_obat;
            }
        }
    }
    else
    {
        printf("Anda tidak memiliki akses terhadap fitur ini!\n");
    }
}

void printDokter(Denah *d, DatabaseDokter *dd)
{
    printf("+----------------------+----------+\n");
    printf("| %-20s | %-8s |\n", "Username", "Ruangan");
    printf("+----------------------+----------+\n");

    for (int i = 0; i < dd->jumlah; i++)
    {
        int ruang = dd->dokter[i].ruang;
        if (ruang == -1)
        {
            printf("| %-20s | %-8s |\n", dd->dokter[i].data->username, "-");
        }
        else
        {
            printf("| %-20s | %s |\n", dd->dokter[i].data->username, ruanganDokterStr(d, dd, i));
        }
    }

    printf("+----------------------+----------+\n");
}

void diagnosisPasien(Pengguna *current_user, Denah *denahRumahSakit, DatabaseDokter *dd, DatabasePasien *dp, DatabasePenyakit *dbP)
{
    if (strcmp(current_user->role, "dokter") == 0)
    {

        if (strcmp(current_user->role, "dokter") != 0)
        {
            printf("Akses ditolak: Anda bukan dokter.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        // 1. Cek dokter
        int doctorRoomRow = -1;
        int doctorRoomCol = -1;

        Dokter *dokterInfo = NULL;
        for (int i = 0; i < dd->jumlah; i++)
        {
            if (dd->dokter[i].data->id == current_user->id)
            {
                dokterInfo = &dd->dokter[i];
                break;
            }
        }

        if (dokterInfo == NULL)
        {
            printf("Error: Data dokter tidak ditemukan.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        int foundRoom = 0;
        for (int r = 0; r < denahRumahSakit->baris; r++)
        {
            for (int c = 0; c < denahRumahSakit->kolom; c++)
            {
                if (denahRumahSakit->grid[r][c].dokter != NULL &&
                    denahRumahSakit->grid[r][c].dokter->data->id == current_user->id)
                {
                    doctorRoomRow = r;
                    doctorRoomCol = c;
                    foundRoom = 1;
                    break;
                }
            }
            if (foundRoom)
                break;
        }

        if (!foundRoom)
        {
            printf("Dokter tidak berada di ruangan manapun.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        // 2. Cek Pasien
        Ruangan *currentRoom = &denahRumahSakit->grid[doctorRoomRow][doctorRoomCol];

        if (isQueueEmpty(&currentRoom->pasien))
        {
            printf("Tidak ada pasien yang sedang diobati di ruangan ini.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        int patientId = currentRoom->pasien.idxHead->infoint;
        Pasien *patientdata;

        if (patientId != IDX_UNDEFF)
        {
            for (int i = 0; i < dp->jumlah; i++)
            {
                if (dp->pasien[i].data->id == patientId)
                {
                    patientdata = &dp->pasien[i];
                    printf("Nama Pasien : %s\n", dp->pasien[i].data->username);
                }
            }
        }

        // 3. Memulai diagnosis
        Pasien *pasien = patientdata;
        Pengguna *penggunaPasien = pasien->data;
        printf("Memulai proses diagnosis untuk pasien: %s (ID: %d)\n", penggunaPasien->username, penggunaPasien->id);
        printf("Data kondisi pasien:\n");
        printf("  Suhu Tubuh: %.2f C\n", pasien->suhu_tubuh);
        printf("  Tekanan Darah: %d/%d mmHg\n", pasien->tekanan_darah_sistolik, pasien->tekanan_darah_diastolik);
        printf("  Detak Jantung: %d bpm\n", pasien->detak_jantung);
        printf("  Saturasi Oksigen: %.2f %%\n", pasien->saturasi_oksigen);
        printf("  Kadar Gula Darah: %d mg/dL\n", pasien->kadar_gula_darah);
        printf("  Berat Badan: %.2f kg\n", pasien->berat_badan);
        printf("  Tinggi Badan: %d cm\n", pasien->tinggi_badan);
        printf("  Kadar Kolesterol: %d mg/dL\n", pasien->kadar_kolesterol);
        printf("  Trombosit: %d /uL\n", pasien->trombosit);
        printf("--------------------------------------------------\n");

        boolean terdiagnosis = FALSE;
        for (int i = 0; i < dbP->jumlah; i++)
        {
            Penyakit penyakit = dbP->data[i];
            boolean kondisiCocok = TRUE;

            if (!(pasien->suhu_tubuh >= penyakit.suhu_tubuh_min && pasien->suhu_tubuh <= penyakit.suhu_tubuh_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !(pasien->tekanan_darah_sistolik >= penyakit.tekanan_darah_sistolik_min && pasien->tekanan_darah_sistolik <= penyakit.tekanan_darah_sistolik_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !(pasien->tekanan_darah_diastolik >= penyakit.tekanan_darah_diastolik_min && pasien->tekanan_darah_diastolik <= penyakit.tekanan_darah_diastolik_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !(pasien->detak_jantung >= penyakit.detak_jantung_min && pasien->detak_jantung <= penyakit.detak_jantung_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !(pasien->saturasi_oksigen >= penyakit.saturasi_oksigen_min && pasien->saturasi_oksigen <= penyakit.saturasi_oksigen_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !((float)pasien->kadar_gula_darah >= penyakit.kadar_gula_darah_min && (float)pasien->kadar_gula_darah <= penyakit.kadar_gula_darah_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !(pasien->berat_badan >= penyakit.berat_badan_min && pasien->berat_badan <= penyakit.berat_badan_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !(pasien->tinggi_badan >= penyakit.tinggi_badan_min && pasien->tinggi_badan <= penyakit.tinggi_badan_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !(pasien->kadar_kolesterol >= penyakit.kadar_kolesterol_min && pasien->kadar_kolesterol <= penyakit.kadar_kolesterol_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok && !(pasien->trombosit >= penyakit.trombosit_min && pasien->trombosit <= penyakit.trombosit_max))
            {
                kondisiCocok = FALSE;
            }
            if (kondisiCocok)
            {
                strncpy(pasien->riwayat_penyakit, penyakit.nama_penyakit, sizeof(pasien->riwayat_penyakit) - 1);
                pasien->riwayat_penyakit[sizeof(pasien->riwayat_penyakit) - 1] = '\0';

                printf("Pasien %s (ID: %d) terdiagnosis %s!\n", penggunaPasien->username, penggunaPasien->id, penyakit.nama_penyakit);
                terdiagnosis = TRUE;
                break;
            }
        }
        if (!terdiagnosis)
        {
            printf("Pasien %s (ID: %d) tidak terdiagnosis penyakit apapun.\n", penggunaPasien->username, penggunaPasien->id);
            strncpy(pasien->riwayat_penyakit, "Tidak terdiagnosis", sizeof(pasien->riwayat_penyakit) - 1);
            pasien->riwayat_penyakit[sizeof(pasien->riwayat_penyakit) - 1] = '\0';
        }
    }
}

void lihatDompet(DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "dokter") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    printf("Banarich milik Anda saat ini adalah %d Banarich.\n", current_user->banarich);
}