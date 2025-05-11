#ifndef FUNCTION_H
#define FUNCTION_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"

#define MAX_PENYAKIT 100

void welcomePage();
void perintahPage();

void createDatabaseUser(DatabasePengguna *db);
void addNewUser(DatabasePengguna *db, Pengguna p);
int searchUser(DatabasePengguna *db, const char *username);
int caseInsensitiveChecker(DatabasePengguna **db, const char *username);
void freeDatabasePengguna(DatabasePengguna *db);

void createDatabasePasien(DatabasePasien *dp);
void addNewPasien(DatabasePasien *dp, Pasien pasien_baru);
void freeDatabasePasien(DatabasePasien *dp);

void createDatabaseDokter(DatabaseDokter *dd);
void addNewDokter(DatabaseDokter *dd, Dokter dokter_baru);
void freeDatabaseDokter(DatabaseDokter *dd);

int doesFolderExist(const char *nama_folder);
void makeFolder(const char *nama_folder);

void loadUser(char *nama_folder_buka, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, Manager *manager);
void saveUser(DatabasePengguna *db, DatabasePasien *dp);

void loginPengguna(DatabasePengguna *db, boolean *status_login, Pengguna *current_user);
void registerPasien(DatabasePengguna *db, boolean *status_login);

void muatUserCSV(DatabasePengguna *db, const char *filename);
void muatDokterDariUser(DatabasePengguna *dbUser, DatabaseDokter *dbDok);
void muatDenahDariConfig(const char *filename, Denah *d, DatabaseDokter *dbDok, DatabasePengguna *dbUser);
void lihatDenah(Denah d);

void help(Pengguna *current_user, DatabasePengguna *db);
int hitungRole(DatabasePengguna *db, const char *role_type);
void lihatDetailRuangan(Denah d, DatabasePengguna db, const char *kode);

void lupaPassword(DatabasePengguna *db);
void keluarProgram(DatabasePengguna *db, DatabasePasien *dp, boolean *status);
void logout(boolean *status_login, Pengguna *current_user);

void tambahDokter(DatabasePengguna *db, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);

#endif