#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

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

void loadFiles(char *nama_folder_buka, Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabaseObat *dob, DatabasePenyakit *dpy, MapObatPenyakit *m, Manager *manager)
{
    if (!doesFolderExist(nama_folder_buka))
    {
        printf("Folder '%s' tidak ditemukan.\n", nama_folder_buka);
        return;
    }

    loadUser(nama_folder_buka, db, dp, dd, manager);
    loadObat(nama_folder_buka, dob);
    loadPenyakit(nama_folder_buka, dpy);
    loadObatPenyakit(nama_folder_buka, dob, m);
    loadConfig(nama_folder_buka, d, dd, db, dp, dob, m, dpy);
}

void saveFiles(Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabasePenyakit *dpy, DatabaseObat *dob, MapObatPenyakit *dbOP, Manager *manager)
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

    saveUser(db, dp, nama_folder_tutup);
    savePenyakit(dpy, nama_folder_tutup);
    saveObat(dob, nama_folder_tutup);
    saveObatPenyakit(dbOP, nama_folder_tutup);
    saveConfig(d, dp, nama_folder_tutup);

    loadFiles(nama_folder_tutup, d, db, dp, dd, dob, dpy, dbOP, manager);
}