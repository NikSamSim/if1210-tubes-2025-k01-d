#ifndef FUNCTION_H
#define FUNCTION_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"

#define MAX_PENYAKIT 100

// INTERFACE
void clearScreen();
void nimonsHi();
void nimonsHospital();
void perintahPage();
void nimonsLove();
void nimonsBye();
void thankYou();
void fiturBelumLogin();
void fiturPasien();
void fiturDokter();
void fiturManager();

void createDatabaseUser(DatabasePengguna *db);
boolean isDatabaseUserEmpty(DatabasePengguna *db);
void addNewUser(DatabasePengguna *db, Pengguna p);
int searchUser(DatabasePengguna *db, const char *username);
int caseInsensitiveChecker(DatabasePengguna **db, const char *username);
void freeDatabasePengguna(DatabasePengguna *db);

void createDatabasePasien(DatabasePasien *dp);
void addNewPasien(DatabasePasien *dp, Pasien pasien_baru);
void freeDatabasePasien(DatabasePasien *dp);

void createDatabaseDokter(DatabaseDokter *dd);
void addNewDokter(DatabaseDokter *dd, Pengguna p);
void assignDokter(Denah *d, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);
void printDokter(Denah *d, DatabaseDokter *dd);

int doesFolderExist(const char *nama_folder);
void makeFolder(const char *nama_folder);

void printDataPengguna(DatabasePengguna *db, DatabasePasien *dp);
void loadUser(char *nama_folder_buka, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, Manager *manager);
void saveUser(DatabasePengguna *db, DatabasePasien *dp, const char *nama_folder_tutup);

void loginPengguna(DatabasePengguna *db, boolean *status_login, Pengguna *current_user);
void lihatAkun(Pengguna *current_user, boolean *status_login);
void registerPasien(DatabasePengguna *db, DatabasePasien *dp, boolean *status_login);
void muatDenahDariConfig(const char *folderPath, Denah *d, DatabaseDokter *dbDok, DatabasePengguna *dbUser, DatabasePasien *dbPasien, DatabaseObat *dbObat);
void lihatDenah(Denah, boolean *status_login);
void lihatDetailRuangan(Denah d, DatabasePengguna db, boolean *status_login);
void lihatSeluruhAntrian(Denah d, DatabasePengguna db, Pengguna *current_user);

void help(Pengguna *current_user,
          Manager *mgr,
          DatabaseDokter *dd,
          DatabasePasien *dp);
int hitungManager(Manager *mgr);
int hitungDokter(DatabaseDokter *dd);
int hitungPasien(DatabasePasien *dp);

int searchPasien(DatabasePasien *dp, const char *username);
void printPasien(DatabasePasien *dp);

void lupaPassword(DatabasePengguna *db, boolean *status_pengguna);
void keluarProgram(Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabasePenyakit *dpy, DatabaseObat *dob, MapObatPenyakit *dbOP, Manager *manager, boolean *status);
void freeDatabasePengguna(DatabasePengguna *db);
void freeDatabasePasien(DatabasePasien *dp);
void freeDatabaseDokter(DatabaseDokter *dd);

void logout(boolean *status_login, Pengguna *current_user);

void createList(List *l);
void insertLast(List *l, const char *val);
void deleteAt(List *l, int idx);
void freeList(List *l);
void printListObat(ListObat *lo);

void printInventory(DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);

void createStack(Stack *s);
void copyStack(Stack *in, Stack *out);
int lengthStack(Stack *s);
boolean isStackEmpty(Stack *s);
boolean isStackFull(Stack *s);
void push(Stack *s, Obat *val);
Obat pop(Stack *s);
Obat peek(Stack *s);
void freeStack(Stack *s);

void createLinkedListInt(LinkedListInt **L, int info);
boolean isLinkedListIntEmpty(LinkedListInt *L);
void freeLinkedListInt(LinkedListInt *L);
int indexofLinkedListInt(LinkedListInt *L, int value);
int lengthLinkedListInt(LinkedListInt *L);
int getElementAtLinkedListInt(LinkedListInt *L, int idx);
void setElementAtLinkedListInt(LinkedListInt *L, int idx, int value);
void insertFirstLinkedListInt(LinkedListInt **L, int value);
void insertLastLinkedListInt(LinkedListInt **L, int value);
void insertAtLinkedListInt(LinkedListInt **L, int value, int idx);
void deleteFirstLinkedListInt(LinkedListInt **L, int *value);
void deleteLastLinkedListInt(LinkedListInt **L, int *value);
void deleteAtLinkedListInt(LinkedListInt **L, int idx, int *value);

void createQueue(Queue *q);
void freeQueue(Queue *q);
int headQueue(Queue *q);
int tailQueue(Queue *q);
boolean isQueueEmpty(Queue *q);
int sizeQueue(Queue *q);
void enqueue(Queue *q, int value);
int dequeue(Queue *q);
int indexofQueue(Queue *q, int value);

void lihatUser(DatabasePengguna *db, DatabasePasien *dp);
void lihatPasien(DatabasePengguna *db, DatabasePasien *dp, Pengguna current_user);
void lihatDokter(DatabasePengguna *db, Pengguna current_user);

void tambahDokter(DatabasePengguna *db, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);
void cariPasien(DatabasePasien *dp, Pengguna *current_user);
void cariUser(DatabasePengguna *db, DatabasePasien *dp, Pengguna *currentUser);
void cariDokter(DatabaseDokter *dd, Pengguna *currentUser);
void loadObat(const char *folder_name, DatabaseObat *db);
void loadPenyakit(const char *folder_name, DatabasePenyakit *db);
void printObat(DatabaseObat db);
void printPenyakit(DatabasePenyakit db);
int searchIndeksPenyakit(DatabasePenyakit *dpy, const char *nama_penyakit);
int searchIndeksPenyakitdiMap(MapObatPenyakit *m, int id);
void initDatabaseObat(DatabaseObat *db);
void initDatabasePenyakit(DatabasePenyakit *db);
void freeDatabasePenyakit(DatabasePenyakit *db);
void savePenyakit(DatabasePenyakit *dpy, const char *nama_folder_tutup);

void minumObat(MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void minumPenawar(DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void saveObat(DatabaseObat *dob, const char *nama_folder_tutup);
void freeDatabaseObat(DatabaseObat *db);
void printMapObatPenyakit(MapObatPenyakit *map);
void loadObatPenyakit(char *folder_name, DatabaseObat *dbO, MapObatPenyakit *dbOP);
void initMapObatPenyakit(MapObatPenyakit *map);
void savePenyakitObat(MapObatPenyakit *dbOP, const char *nama_folder_tutup);

void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);

void loadFiles(char *nama_folder_buka, Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabaseObat *dob, DatabasePenyakit *dpy, MapObatPenyakit *m, Manager *manager);
void saveFiles(Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabasePenyakit *dpy, DatabaseObat *dob, MapObatPenyakit *dbOP, Manager *manager);
void ngobatin(Pengguna *current_user, Denah *denahRumahSakit, DatabaseDokter dd, DatabasePenyakit *dpy, DatabasePasien *dp, MapObatPenyakit *m);

void createListObat(ListObat *l);
boolean isListObatEmpty(ListObat *l);
boolean isIdxListObatValid(ListObat *l, int idx);
void insertFirstListObat(ListObat *l, Obat *val);
void insertAtListObat(ListObat *l, Obat *val, int idx);
void insertLastListObat(ListObat *l, Obat *val);
void deleteAtListObat(ListObat *l, Obat *val, int idx);
void freeListObat(ListObat *l);

void diagnosisPasien(Pengguna *current_user, Denah *denahRumahSakit, DatabaseDokter *dd, DatabasePasien *dp, DatabasePenyakit *dbP);
void saveConfig(Denah *d, DatabasePasien *dbPasien, char *nama_folder_tutup);
#endif