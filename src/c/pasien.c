#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void createDatabasePasien(DatabasePasien *dp)
{
    dp->pasien = (Pasien *)malloc(sizeof(Pasien) * MAX_CAPACITY);
    dp->jumlah = 0;
    dp->kapasitas = MAX_CAPACITY;

    for (int i = 0; i < MAX_CAPACITY; i++)
    {
        dp->pasien[i].inventory.data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
        dp->pasien[i].inventory.jumlah = 0;
        dp->pasien[i].inventory.kapasitas = MAX_CAPACITY;
        createStack(&dp->pasien[i].perut);
    }
}

void addNewPasien(DatabasePasien *dp, Pasien pasien_baru)
{
    if (dp->jumlah >= dp->kapasitas)
    {
        dp->kapasitas *= 2;
        Pasien *slot_baru = realloc(dp->pasien, sizeof(Pasien) * dp->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        dp->pasien = slot_baru;
    }
    dp->pasien[dp->jumlah++] = pasien_baru;
}

int searchPasien(DatabasePasien *dp, const char *username)
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        if (strcmp(dp->pasien[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

int searchPasienById(DatabasePasien *dp, int id_pasien)
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        if (dp->pasien[i].data->id == id_pasien)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi)
{
    for (int row = 0; row < denah_rs.baris; row++)
    {
        for (int col = 0; col < denah_rs.kolom; col++)
        {
            Queue pasien;
            createQueue(&pasien);
            copyQueue(&denah_rs.grid[row][col].pasien, &pasien);
            for (int i = 0; i < denah_rs.grid[row][col].jumlah_pasien; i++)
            {

                int id_pasien = dequeue(&pasien);
                if (id_pasien == pasien_dicari->data->id)
                {
                    *ruangan = row * col + col;
                    *posisi = i + 1;
                    return;
                }
            }
        }
    }
    *ruangan = IDX_UNDEFF;
    *posisi = IDX_UNDEFF;
}

void searchPasienInAntrian(Denah denah_rs, DatabasePasien *db_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi)
{
    for (int row = 0; row < denah_rs.baris; row++)
    {
        for (int col = 0; col < denah_rs.kolom; col++)
        {
            Queue pasien;
            createQueue(&pasien);
            copyQueue(&denah_rs.grid[row][col].antrian, &pasien);
            for (int i = 0; i < denah_rs.grid[row][col].jumlah_antrian; i++)
            {
                int id_pasien = dequeue(&pasien);
                if (id_pasien == pasien_dicari->data->id)
                {
                    *ruangan = row * col + col;
                    *posisi = i + 1;
                    return;
                }
            }
        }
    }
    *ruangan = IDX_UNDEFF;
    *posisi = IDX_UNDEFF;
}

void printPasien(DatabasePasien *dp)
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        printf("%s\n", dp->pasien[i].data->username);
    }
}

void deletePasien(DatabasePasien *dp, int idx)
{
    for (int i = idx; i < dp->jumlah - 1; i++)
    {
        dp->pasien[i] = dp->pasien[i + 1];
    }
    dp->jumlah--;
}

void freeDatabasePasien(DatabasePasien *dp)
{
    free(dp->pasien);
    dp->pasien = NULL;
    dp->jumlah = 0;
    dp->kapasitas = 0;
}
void printNyawa(int nyawa)
{
    for (int i = 0; i < 3; i++)
    {
        if (i < nyawa)
            printf("🔴");
        else
            printf("⚫");
    }
    printf("\n");
}

void freeRiwayatPenyakit(Pasien *p)
{
    if (p == NULL)
        return;
    p->riwayat_penyakit[0] = '\0';
}

boolean compareListObat(Stack *perut, ListObat list_obat_dokter)
{
    if (perut->idx_top + 1 != list_obat_dokter.jumlah)
    {
        return FALSE;
    }

    int n = list_obat_dokter.jumlah;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(perut->data[i]->nama, list_obat_dokter.data[i].nama) != 0)
        {
            return FALSE;
        }
    }
    return TRUE;
}

void printInventory(DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int found = searchPasien(dp, current_user->username);
    if (found == -1)
    {
        printf("Pasien tidak ditemukan.\n");
        return;
    }

    Pasien *pasien = &dp->pasien[found];

    if (pasien->inventory.jumlah == 0)
    {
        printf("Inventory kosong!\n");
        return;
    }

    printf("Isi inventory:\n");
    for (int i = 0; i < pasien->inventory.jumlah; i++)
    {
        if (i > 0)
            printf(" -> ");
        printf("%s", pasien->inventory.data[i].nama);
    }
    printf("\n");
}

int idxRuanganPasien(Denah *denah_rs, Pasien *current_pasien)
{
    for (int i = 0; i < denah_rs->baris; i++)
    {
        for (int j = 0; j < denah_rs->kolom; j++)
        {
            Ruangan *ruangan_pasien = &denah_rs->grid[i][j];
            if (ruangan_pasien != NULL && ruangan_pasien->pasien.idxHead != NULL)
            {
                int id_pasien_terdepan = ruangan_pasien->pasien.idxHead->infoint;
                if (id_pasien_terdepan == current_pasien->data->id)
                {
                    return i * denah_rs->kolom + j;
                }
            }
        }
    }
    return IDX_UNDEFF;
}

void antrianSaya(Denah denah_rs, DatabasePasien db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int indeks_pasien = searchPasienById(&db_pasien, current_user->id);
    Pasien saya = db_pasien.pasien[indeks_pasien];
    int ruangan_saya_inside;
    int posisi_saya_inside;
    searchPasienInRuangan(denah_rs, &db_pasien, &saya, &ruangan_saya_inside, &posisi_saya_inside);

    if (ruangan_saya_inside != IDX_UNDEFF)
    {
        printf("Anda sedang berada di dalam ruangan dokter!\n");
    }

    else
    {
        int ruangan_saya_outside;
        int posisi_saya_outside;
        searchPasienInAntrian(denah_rs, &db_pasien, &saya, &ruangan_saya_outside, &posisi_saya_outside);
        if (ruangan_saya_outside == IDX_UNDEFF)
        {
            printf("Anda belum terdaftar dalam antrian check-up!\n");
        }
        else
        {
            int row = ruangan_saya_outside / denah_rs.kolom;
            int col = ruangan_saya_outside % denah_rs.kolom;
            static char ruanganStr[20];
            printf("Status antrian Anda:\n");
            printf("Dokter: %s\n", denah_rs.grid[row][col].dokter->data->username);
            sprintf(ruanganStr, "%c%d", 'A' + row, col + 1);
            printf("Ruangan: %s\n", ruanganStr);
            printf("Posisi antrian: %d dari %d\n", posisi_saya_outside, denah_rs.grid[row][col].jumlah_antrian);
        }
    }
};

void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int idx = searchPasien(dp, current_user->username);

    if (idx == -1)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }
    Pasien *current_pasien = &dp->pasien[idx];
    ListObat *inventory = &current_pasien->inventory;
    Stack *perut = &current_pasien->perut;

    if (strlen(current_pasien->riwayat_penyakit) == 0)
    {
        printf("\nAnda belum terdiagnosis penyakit apapun!\n");
        return;
    }

    if (inventory->jumlah == 0)
    {
        printf("Inventory kosong! Tidak ada obat untuk diminum.\n");
        return;
    }

    printf("\n============ DAFTAR OBAT ============\n");
    for (int i = 0; i < inventory->jumlah; i++)
    {
        printf("%d. %s\n", i + 1, inventory->data[i].nama);
    }

    printf("Pilih obat untuk diminum: ");
    int x;
    scanf("%d", &x);
    x--;

    if (x < 0 || x > inventory->jumlah - 1)
    {
        printf("Pilihan obat tidak valid!\n");
        clearInputBuffer();
        return;
    }

    int indeks_penyakit = searchPenyakitByNama(dpy, current_pasien->riwayat_penyakit);
    int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, dpy->data[indeks_penyakit].id_penyakit);
    ListObat *list_obat_dokter = &m->data[indeks_penyakit_map].list_obat;

    char nama_obat_diminum[MAX_STRING];
    strcpy(nama_obat_diminum, inventory->data[x].nama);

    if (x >= 0 && x < inventory->jumlah)
    {
        push(perut, &inventory->data[x]);
        printf("GLEKGLEKGLEK... ");
        printf("Nama obat: %s\n", inventory->data[x].nama);
        printf("berhasil diminum!!!\n");
        Obat o;
        deleteAtListObat(inventory, &o, x);

        int idx_last = lengthStack(perut) - 1;
        boolean cek = (strcmp(nama_obat_diminum, list_obat_dokter->data[idx_last].nama) == 0);
        if (!cek)
        {
            printf("\nGawat! Anda salah minum obat!\n");
            current_pasien->nyawa--;
        }
        printNyawa(current_pasien->nyawa);
        if (current_pasien->nyawa == 0)
        {
            int idx_ruangan_pasien = idxRuanganPasien(denah_rs, current_pasien);
            int row = idx_ruangan_pasien / denah_rs->kolom;
            int col = idx_ruangan_pasien % denah_rs->kolom;

            int id_pasien_dihapus;

            int ruangan_pasien_inside;
            int posisi_pasien_inside;
            searchPasienInRuangan(*denah_rs, dp, current_pasien, &ruangan_pasien_inside, &posisi_pasien_inside);

            if (ruangan_pasien_inside != IDX_UNDEFF)
            {
                int indeks_pasien_inside = posisi_pasien_inside - 1;
                deleteAtLinkedListInt(&denah_rs->grid[row][col].pasien.idxHead, indeks_pasien_inside, &indeks_pasien_inside);
            }
            else
            {
                int ruangan_pasien_antri;
                int posisi_pasien_diantrian;
                searchPasienInRuangan(*denah_rs, dp, current_pasien, &ruangan_pasien_antri, &posisi_pasien_diantrian);
                if (ruangan_pasien_antri != IDX_UNDEFF)
                {
                    int indeks_pasien_diantrian = posisi_pasien_diantrian - 1;
                    deleteAtLinkedListInt(&denah_rs->grid[row][col].pasien.idxHead, indeks_pasien_diantrian, &id_pasien_dihapus);
                }
            }

            deletePasien(dp, idx);
            *status_login = FALSE;
            strcpy(current_user->username, "");
            strcpy(current_user->role, "");

            printf("Nyawa habis! Anda dikeluarkan dari rumah sakit.\n");
        }
        clearInputBuffer();
    }
    else
    {
        printf("Pilihan nomor tidak tersedia!\n");
    }
}

void minumPenawar(DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int idx = searchPasien(dp, current_user->username);

    if (idx == -1)
    {
        printf("Pasien tidak ditemukan.\n");
        return;
    }
    Pasien *pasien = &dp->pasien[idx];
    ListObat *inventory = &pasien->inventory;
    Stack *perut = &pasien->perut;

    if (isStackEmpty(perut))
    {
        printf("Perut kosong!! Belum ada obat yang dimakan\n");
    }
    else
    {
        Obat obat;
        pop(perut, &obat);
        printf("Uwekkk!!!\n");
        printf("Nama obat: %s\n", obat.nama);
        printf("Obat keluar dan kembali ke inventory\n");
        insertLastListObat(inventory, &obat);
        if (pasien->nyawa < 3)
        {
            pasien->nyawa++;
        }

        printf("Sisa nyawa: ");
        printNyawa(pasien->nyawa);
    }
}

void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int indeks_pasien = searchPasien(dp, current_user->username);
    if (indeks_pasien == IDX_UNDEFF)
    {
        printf("Data pasien pengguna tidak ditemukan!\n");
        return;
    }

    Pasien *current_pasien = &dp->pasien[indeks_pasien];

    int idx_ruangan_pasien = idxRuanganPasien(d, current_pasien);
    if (idx_ruangan_pasien == IDX_UNDEFF)
    {
        printf("Anda bukan pasien terdepan dalam antrian! Anda tidak memiliki akses terhadap fitur ini.\n");
        return;
    }

    if ((strlen(current_pasien->riwayat_penyakit) == 0) || (lengthStack(&current_pasien->perut) == 0 && current_pasien->inventory.jumlah == 0))
    {
        printf("\nKamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    printf("\nDokter sedang memeriksa keadaanmu... \n\n");

    if (current_pasien->inventory.jumlah > 0)
    {
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        return;
    }

    int indeks_penyakit = searchPenyakitByNama(dpy, current_pasien->riwayat_penyakit);
    int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, dpy->data[indeks_penyakit].id_penyakit);

    ListObat *list_obat_dokter = &m->data[indeks_penyakit_map].list_obat;
    int length = lengthStack(&current_pasien->perut);

    boolean cocok = TRUE;
    Stack copy_perut;
    createStack(&copy_perut);
    copyStack(&current_pasien->perut, &copy_perut);

    ListObat list_minum;
    createListObat(&list_minum);

    for (int i = length - 1; i >= 0; i--)
    {
        Obat obat;
        pop(&copy_perut, &obat);
        insertLastListObat(&list_minum, &obat);
        if (strlen(obat.nama) == 0)
        {
            cocok = FALSE;
        }
        if (obat.id != list_minum.data[i].id)
        {
            cocok = FALSE;
        }
    }

    if (cocok && length > 0)
    {
        int row = idx_ruangan_pasien / d->kolom;
        int col = idx_ruangan_pasien % d->kolom;
        d->grid[row][col].dokter->aura++;
        dequeue(&d->grid[row][col].pasien);
        printf("\nSelamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
        nimonsLove();
        return;
    }

    printf("Maaf, tapi kamu masih belum bisa pulang!\n");
    printf("\nUrutan peminuman obat yang diharapkan:\n");
    printListObat(list_obat_dokter);

    printf("\nUrutan obat yang kamu minum:\n");
    if (isStackEmpty(&current_pasien->perut))
    {
        printf("-");
    }
    else
    {
        for (int i = 0; i < list_minum.jumlah; i++)
        {
            printf("%d. %s\n", i + 1, list_minum.data[i].nama);
        }
    }

    printf("\n\nSilahkan kunjungi dokter untuk meminta penawar yang sesuai !\n");

    freeListObat(&list_minum);
    freeStack(&copy_perut);
    freeStack(&current_pasien->perut);
    freeListObat(&current_pasien->inventory);
    freeRiwayatPenyakit(current_pasien);
}

void daftarCheckup(Denah *d, DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Anda harus login terlebih dahulu untuk melakukan checkup.\n");
        return;
    }
    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Fitur ini hanya untuk pasien.\n");
        return;
    }

    int dokter_tersedia = 0;
    for (int i = 0; i < d->baris; i++)
    {
        for (int j = 0; j < d->kolom; j++)
        {
            Ruangan *r = &d->grid[i][j];
            if (r->dokter != NULL && (r->jumlah_pasien < d->kapasitas_ruangan || r->jumlah_antrian < d->kapasitas_antrian))
            {
                dokter_tersedia = 1;
                break;
            }
        }
        if (dokter_tersedia)
            break;
    }
    if (!dokter_tersedia)
    {
        printf("Semua dokter sudah penuh antriannya. Anda tidak dapat mendaftar check-up saat ini.\n");
        return;
    }

    int idx_pasien = searchPasien(dp, current_user->username);
    if (idx_pasien == -1)
    {
        printf("Data pasien tidak ditemukan.\n");
        return;
    }
    if (dp->pasien[idx_pasien].status_checkup == 1)
    {
        printf("Anda sudah terdaftar dalam antrian check-up!\n");
        printf("Silakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
        return;
    }

    float suhu_tubuh;
    int tekanan_sistolik, tekanan_diastolik, detak_jantung, kadar_gula, kadar_kolesterol, kadar_kolesterol_ldl, trombosit, tinggi_badan;
    float berat_badan, saturasi_oksigen;

    printf("Silakan masukkan data check-up Anda:\n");
    do
    {
        printf("Suhu Tubuh (Celcius): ");
        scanf("%f", &suhu_tubuh);
        if (suhu_tubuh <= 0)
            printf("Suhu tubuh harus berupa angka positif!\n");
    } while (suhu_tubuh <= 0);

    do
    {
        printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
        scanf("%d %d", &tekanan_sistolik, &tekanan_diastolik);
        if (tekanan_sistolik <= 0 || tekanan_diastolik <= 0)
            printf("Tekanan darah harus berupa angka positif!\n");
    } while (tekanan_sistolik <= 0 || tekanan_diastolik <= 0);

    do
    {
        printf("Detak Jantung (bpm): ");
        scanf("%d", &detak_jantung);
        if (detak_jantung <= 0)
            printf("Detak jantung harus berupa angka positif!\n");
    } while (detak_jantung <= 0);

    do
    {
        printf("Saturasi Oksigen (%%): ");
        scanf("%f", &saturasi_oksigen);
        if (saturasi_oksigen <= 0)
            printf("Saturasi oksigen harus berupa angka positif!\n");
    } while (saturasi_oksigen <= 0);

    do
    {
        printf("Kadar Gula Darah (mg/dL): ");
        scanf("%d", &kadar_gula);
        if (kadar_gula <= 0)
            printf("Kadar gula darah harus berupa angka positif!\n");
    } while (kadar_gula <= 0);

    do
    {
        printf("Berat Badan (kg): ");
        scanf("%f", &berat_badan);
        if (berat_badan <= 0)
            printf("Berat badan harus berupa angka positif!\n");
    } while (berat_badan <= 0);

    do
    {
        printf("Tinggi Badan (cm): ");
        scanf("%d", &tinggi_badan);
        if (tinggi_badan <= 0)
            printf("Tinggi badan harus berupa angka positif!\n");
    } while (tinggi_badan <= 0);

    do
    {
        printf("Kadar Kolestrol (mg/dL): ");
        scanf("%d", &kadar_kolesterol);
        if (kadar_kolesterol <= 0)
            printf("Kadar kolestrol harus berupa angka positif!\n");
    } while (kadar_kolesterol <= 0);

    do
    {
        printf("Kadar Kolestrol LDL (mg/dL): ");
        scanf("%d", &kadar_kolesterol_ldl);
        if (kadar_kolesterol_ldl <= 0)
            printf("Kadar kolestrol LDL harus berupa angka positif!\n");
    } while (kadar_kolesterol_ldl <= 0);

    do
    {
        printf("Trombosit (ribu/uL): ");
        scanf("%d", &trombosit);
        if (trombosit <= 0)
            printf("Trombosit harus berupa angka positif!\n");
    } while (trombosit <= 0);

    Pasien *pasien = &dp->pasien[idx_pasien];
    pasien->suhu_tubuh = suhu_tubuh;
    pasien->tekanan_darah_sistolik = tekanan_sistolik;
    pasien->tekanan_darah_diastolik = tekanan_diastolik;
    pasien->detak_jantung = detak_jantung;
    pasien->saturasi_oksigen = saturasi_oksigen;
    pasien->kadar_gula_darah = kadar_gula;
    pasien->berat_badan = berat_badan;
    pasien->tinggi_badan = tinggi_badan;
    pasien->kadar_kolesterol = kadar_kolesterol;
    pasien->kadar_kolesterol = kadar_kolesterol_ldl;
    pasien->trombosit = trombosit;

    printf("\nBerikut adalah daftar dokter yang tersedia:\n");
    int pilihan_dokter = -1, count = 0;
    int ruangan_tersedia[100][2];
    for (int i = 0; i < d->baris; i++)
    {
        for (int j = 0; j < d->kolom; j++)
        {
            Ruangan *r = &d->grid[i][j];
            if (r->dokter != NULL)
            {
                printf("%d. Dr. %s - Ruangan %c%d (Antrian: %d orang) - Aura %d\n", count + 1, r->dokter->data->username, 'A' + i, j + 1, r->jumlah_pasien + r->jumlah_antrian, r->dokter->aura);
                ruangan_tersedia[count][0] = i;
                ruangan_tersedia[count][1] = j;
                count++;
            }
        }
    }
    if (count == 0)
    {
        printf("Tidak ada dokter yang tersedia saat ini.\n");
        return;
    }
    do
    {
        printf("Pilih dokter (1-%d): ", count);
        scanf("%d", &pilihan_dokter);
    } while (pilihan_dokter < 1 || pilihan_dokter > count);

    int row = ruangan_tersedia[pilihan_dokter - 1][0];
    int col = ruangan_tersedia[pilihan_dokter - 1][1];
    Ruangan *ruangan = &d->grid[row][col];

    if (ruangan->jumlah_pasien < d->kapasitas_ruangan)
    {
        enqueue(&ruangan->pasien, pasien->data->id);
        ruangan->jumlah_pasien++;
        pasien->status_checkup = 1;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda langsung masuk ke dalam ruangan Dr. %s di ruangan %c%d.\n", ruangan->dokter->data->username, 'A' + row, col + 1);
        printf("Posisi antrian Anda: %d\n", ruangan->jumlah_pasien);
    }
    else
    {
        if (ruangan->jumlah_antrian >= d->kapasitas_antrian)
        {
            printf("Antrian luar ruangan pada dokter ini sudah penuh. Silakan pilih dokter lain.\n");
            return;
        }
        enqueue(&ruangan->antrian, pasien->data->id);
        ruangan->jumlah_antrian++;
        pasien->status_checkup = 1;
        int posisi_luar = 1;
        LinkedListInt *curr = ruangan->antrian.idxHead;
        while (curr != NULL)
        {
            if (curr->infoint == pasien->data->id)
                break;
            posisi_luar++;
            curr = curr->next;
        }
        int posisi_total = ruangan->jumlah_pasien + posisi_luar;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda terdaftar pada antrian luar ruangan Dr. %s di ruangan %c%d.\n", ruangan->dokter->data->username, 'A' + row, col + 1);
        printf("Posisi antrian Anda: %d\n", posisi_total);
    }
}

void skipAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int idx = searchPasien(db_pasien, current_user->username);

    if (idx == -1)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }

    Pasien *current_pasien = &db_pasien->pasien[idx];
    int ruangan_pasien_didalam;
    int posisi_padien_didalam;
    searchPasienInRuangan(*denah_rs, db_pasien, current_pasien, &ruangan_pasien_didalam, &posisi_padien_didalam);

    int ruangan_antrian_pasien;
    int posisi_pasien;
    searchPasienInAntrian(*denah_rs, db_pasien, current_pasien, &ruangan_antrian_pasien, &posisi_pasien);

    if (ruangan_pasien_didalam != IDX_UNDEFF)
    {
        printf("Anda sedang berada di dalam ruangan dokter!\n");
    }
    else if (ruangan_pasien_didalam == IDX_UNDEFF && ruangan_antrian_pasien == IDX_UNDEFF)
    {
        printf("Skip antrian gagal! Anda tidak sedang terdaftar dalam antrian manapun!\n");
    }
    else if (ruangan_antrian_pasien != IDX_UNDEFF)
    {
        if (posisi_pasien == 1)
        {
            printf("Anda sudah berada di posisi paling depan antrian! Tidak bisa skip lagi.\n");
        }
        else
        {
            int row = ruangan_antrian_pasien / denah_rs->kolom;
            int col = ruangan_antrian_pasien % denah_rs->kolom;
            moveFirst(&denah_rs->grid[row][col].antrian, current_pasien->data->id);
            int posisi_pasien_afterskip;
            searchPasienInAntrian(*denah_rs, db_pasien, current_pasien, &ruangan_antrian_pasien, &posisi_pasien_afterskip);

            char ruanganStr[10];
            printf("Anda berhasil maju ke depan antrian %s di ruangan %s! \n", denah_rs->grid[row][col].dokter->data->username, ruanganStr);
            printf("Posisi antrian Anda sekarang: %d\n", posisi_pasien_afterskip);
        }
    }
}

void cancelAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int idx = searchPasien(db_pasien, current_user->username);

    if (idx == -1)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }

    Pasien *current_pasien = &db_pasien->pasien[idx];
    int ruangan_pasien_didalam;
    int posisi_padien_didalam;
    searchPasienInRuangan(*denah_rs, db_pasien, current_pasien, &ruangan_pasien_didalam, &posisi_padien_didalam);

    int ruangan_antrian_pasien;
    int posisi_pasien;
    searchPasienInAntrian(*denah_rs, db_pasien, current_pasien, &ruangan_antrian_pasien, &posisi_pasien);

    if (ruangan_pasien_didalam != IDX_UNDEFF)
    {
        printf("Anda sedang berada di dalam ruangan dokter! Pembatalan antrian tidak dapat dilakukan.\n");
    }
    else if (ruangan_antrian_pasien == IDX_UNDEFF)
    {
        printf("Pembatalan antrian gagal! Anda tidak sedang terdaftar dalam antrian manapun!\n");
    }
    else
    {
        int row = ruangan_antrian_pasien / denah_rs->kolom;
        int col = ruangan_antrian_pasien % denah_rs->kolom;
        int indeks_pasien_dilist = posisi_pasien - 1;
        int id_pasien_dihapus;
        deleteAtLinkedListInt(&denah_rs->grid[row][col].antrian.idxHead, indeks_pasien_dilist, &id_pasien_dihapus);
        printf("%d\n", id_pasien_dihapus);

        char ruanganStr[10];
        printf("Anda berhasil keluar dari antrian %s di ruangan %s! \n", denah_rs->grid[row][col].dokter->data->username, ruanganStr);
    }
}