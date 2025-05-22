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

void createDatabasePasien(DatabasePasien *dp);
void addNewPasien(DatabasePasien *dp, Pasien pasien_baru);

void createDatabaseDokter(DatabaseDokter *dd);
void addNewDokter(DatabaseDokter *dd, Dokter dokter_baru);
void assignDokter(Denah *d, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);
void printDokter(DatabaseDokter *dd);

int doesFolderExist(const char *nama_folder);
void makeFolder(const char *nama_folder);

void loadUser(char *nama_folder_buka, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, Manager *manager);
void saveUser(DatabasePengguna *db, DatabasePasien *dp, const char *nama_folder_tutup);

void loginPengguna(DatabasePengguna *db, boolean *status_login, Pengguna *current_user);
void lihatAkun(Pengguna *current_user, boolean *status_login);
void registerPasien(DatabasePengguna *db, boolean *status_login);
void muatDokterDariUser(DatabasePengguna *dbUser, DatabaseDokter *dbDok);
void muatDenahDariConfig(const char *filename, Denah *d, DatabaseDokter *dbDok, DatabasePengguna *dbUser);
void lihatDenah(Denah, boolean *status_login);
void lihatDetailRuangan(Denah d, DatabasePengguna db, const char *kode, boolean *status_pengguna);

void help(Pengguna *current_user,
          Manager *mgr,
          DatabaseDokter *dd,
          DatabasePasien *dp);
int hitungManager(Manager *mgr);
int hitungDokter(DatabaseDokter *dd);
int hitungPasien(DatabasePasien *dp);

void lupaPassword(DatabasePengguna *db, boolean *status_pengguna);
void keluarProgram(DatabasePengguna *db, DatabasePasien *dp, DatabasePenyakit *dpP, DatabaseObat *dbO, boolean *status);
void freeDatabasePengguna(DatabasePengguna *db);
void freeDatabasePasien(DatabasePasien *dp);
void freeDatabaseDokter(DatabaseDokter *dd);

void logout(boolean *status_login, Pengguna *current_user);

void createList(List *l);
void insertLast(List *l, const char *val);
void deleteAt(List *l, int idx);

void createStack(Stack *s);
boolean isStackEmpty(Stack *s);
boolean isStackFull(Stack *s);
void push(Stack *s, const char *val);
void *pop(Stack *s, char *val);
char *peek(Stack *s);

void createMap(Map *m);
boolean isMapFull(Map *m);
boolean isMapEmpty(Map *m);
int searchInMap(Map *m, const char *key);
char **getValues(Map *m, const char *key, int *valuesofkey_count);
void insertMap(Map *m, const char *key, const char *value);
void freeMap(Map *m);

void lihatUser(DatabasePengguna db);
void lihatPasien(DatabasePengguna db);
void lihatDokter(DatabasePengguna db);

void tambahDokter(DatabasePengguna *db, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);
void cariPasien(DatabasePasien dp, Pengguna current_user);
void cariUser(DatabasePengguna db, Pengguna currentUser);
void cariDokter(DatabaseDokter dd, Pengguna currentUser);
void loadObat(const char *folder_name, DatabaseObat *db);
void loadPenyakit(const char *folder_name, DatabasePenyakit *db);
void printObat(DatabaseObat db);
void printPenyakit(DatabasePenyakit db);
void initDatabaseObat(DatabaseObat *db);
void initDatabasePenyakit(DatabasePenyakit *db);
void freeDatabasePenyakit(DatabasePenyakit *db);
void savePenyakit(DatabasePenyakit *dpy, const char *nama_folder_tutup);

void minumObat(DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void minumPenawar(DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void saveObat(DatabaseObat *dob, const char *nama_folder_tutup);
void freeDatabaseObat(DatabaseObat *db);

void saveFiles(DatabasePengguna *db, DatabasePasien *dp, DatabasePenyakit *dpy, DatabaseObat *dob);
#endif