#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

void loadFiles(char *nama_folder_buka, Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabaseObat *dob, DatabasePenyakit *dpy, MapObatPenyakit *m, Manager *manager)
{
    if (!doesFolderExist(nama_folder_buka))
    {
        printf("Folder '%s' tidak ditemukan.\n", nama_folder_buka);
        return;
    }
    printf("Loading...\n");
    loadUser(nama_folder_buka, db, dp, dd, manager);
    loadObat(nama_folder_buka, dob);
    loadPenyakit(nama_folder_buka, dpy);
    loadObatPenyakit(nama_folder_buka, dob, m);
    muatDenahDariConfig(nama_folder_buka, d, dd, db, dp, dob);

    printf("Selamat datang kembali di Rumah Sakit Nimons!\n");
}

void saveFiles(Denah *d ,DatabasePengguna *db, DatabasePasien *dp, DatabasePenyakit *dpy, DatabaseObat *dob, MapObatPenyakit *dbOP)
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
    savePenyakitObat(dbOP, nama_folder_tutup);
    saveConfig(d, dp, nama_folder_tutup) ;
}