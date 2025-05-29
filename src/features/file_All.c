#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "adt/map_PenyakitObat/map_PenyakitObat.h"
#include "adt/struct_Manager/struct_Manager.h"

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

void makeFolder(const char *nama_folder)
{
    char perintah[MAX_CAPACITY];
    snprintf(perintah, sizeof(perintah), "mkdir %s", nama_folder);
    system(perintah);
}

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

void saveFiles(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *dob, MapObatPenyakit *db_penggunaOP, Manager *manager)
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

    saveUser(db_pengguna, db_pasien, nama_folder_tutup);
    savePenyakit(db_penyakit, nama_folder_tutup);
    saveObat(dob, nama_folder_tutup);
    saveObatPenyakit(db_penggunaOP, nama_folder_tutup);
    saveConfig(d, db_pasien, nama_folder_tutup);

    loadFiles(nama_folder_tutup, d, db_pengguna, db_pasien, db_dokter, dob, db_penyakit, db_penggunaOP, manager);
}