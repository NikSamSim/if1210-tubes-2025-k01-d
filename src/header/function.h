#ifndef FUNCTION_H
#define FUNCTION_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"

#define MAX_PENYAKIT 100

/***** INTERFACE *****/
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

/***** UTILS *****/
void clearInputBuffer();
void validasiAkses(Pengguna *current_user, boolean *status_login, const char *role);
void toLower(char *s);
int caseInsensitiveChecker(DatabasePengguna **db, const char *username);
void parseCSVField(char *dest, FILE *fp, char delimiter);
int lastIdxUser(DatabasePengguna *db);

/***** PENGGUNA : DATABASE *****/
void createDatabaseUser(DatabasePengguna *db);
boolean isDatabaseUserEmpty(DatabasePengguna *db);
void printDataPengguna(DatabasePengguna *db, DatabasePasien *dp);
void addNewUser(DatabasePengguna *db, Pengguna p);
int searchUser(DatabasePengguna *db, const char *username);
void lihatAkun(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void deleteUser(DatabasePengguna *db, int idx);
void freeDatabasePengguna(DatabasePengguna *db);
;
/***** PENGGUNA : FITUR *****/
void help(Pengguna *current_user,
          Manager *manager,
          DatabaseDokter *db_dokter,
          DatabasePasien *db_pasien);
int hitungManager(Manager *manager);
int hitungDokter(DatabaseDokter *db_dokter);
int hitungPasien(DatabasePasien *db_pasien);
void loginPengguna(DatabasePengguna *db, boolean *status_login, Pengguna *current_user);
void registerPasien(DatabasePengguna *db, DatabasePasien *dp, boolean *status_login);
void lupaPassword(DatabasePengguna *db, boolean *status_pengguna);
void logout(boolean *status_login, Pengguna *current_user);
void keluarProgram(Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabasePenyakit *dpy, DatabaseObat *dob, MapObatPenyakit *dbOP, Manager *manager, boolean *status);
void lihatDenah(Denah, boolean *status_login);
void lihatDetailRuangan(Denah d, DatabasePengguna db, boolean *status_login);

/***** PASIEN : DATABASE *****/
void createDatabasePasien(DatabasePasien *dp);
void addNewPasien(DatabasePasien *dp, Pasien pasien_baru);
void freeDatabasePasien(DatabasePasien *dp);
int searchPasien(DatabasePasien *dp, const char *username);
int searchPasienById(DatabasePasien *dp, int id_pasien);
int indeksRuanganPasien(Denah *denah_rs, Pasien *current_pasien);
void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
void searchPasienInAntrian(Denah denah_rs, DatabasePasien *db_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
void deletePasien(Denah *denah_rs, DatabasePengguna *db, DatabasePasien *dp, Pasien *current_pasien, int idx, Pengguna *current_user, boolean *status_login);
void printPasien(DatabasePasien *dp);
void printInventory(DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);

/***** PASIEN : FITUR *****/
void antrianSaya(Denah denah_rs, DatabasePasien db_pasien, Pengguna *current_user, boolean *status_login);
void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePengguna *db, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void minumPenawar(DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void daftarCheckup(Denah *d, DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void skipAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void cancelAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);

/***** DOKTER : DATABASE *****/
void createDatabaseDokter(DatabaseDokter *dd);
void addNewDokter(DatabaseDokter *dd, Pengguna p);
int ruanganDokter(DatabaseDokter *dd, int i);
char *ruanganDokterStr(Denah *d, DatabaseDokter *dd, int i);
int searchDokterByUsername(DatabaseDokter *dd, const char *username);
int searchDokterById(DatabaseDokter *db_dokter, int *id_dokter);
int searchRuanganDokter(Denah *denah_rs, Pengguna *current_user);
void printDokter(Denah *d, DatabaseDokter *dd);
void freeDatabaseDokter(DatabaseDokter *dd);

/***** DOKTER : FITUR *****/
void diagnosisPasien(Denah *denahRumahSakit, DatabaseDokter *dd, DatabasePasien *dp, DatabasePenyakit *dbP, Pengguna *current_user, boolean *status_login);
void ngobatin(Pengguna *current_user, Denah *denah_rs, DatabaseDokter *dd, DatabasePenyakit *dpy, DatabasePasien *dp, MapObatPenyakit *m, boolean *status_login);

/***** MANAGER : FITUR *****/
void lihatSeluruhAntrian(Denah d, DatabasePengguna db, DatabasePasien dp, Pengguna *current_user);
void lihatUser(DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void lihatPasien(DatabasePengguna *db, DatabasePasien *dp, Pengguna current_user);
void lihatDokter(DatabaseDokter *dd, Pengguna current_user);
void cariPasien(DatabasePasien *dp, Pengguna *current_user);
void cariUser(DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void cariDokter(DatabaseDokter *dd, Pengguna *currentUser);
void tambahDokter(DatabasePengguna *db, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);
void assignDokter(Denah *d, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);

/***** OBAT : DATABASE *****/
void createDatabaseObat(DatabaseObat *db);
Obat getObatById(DatabaseObat *db, int id);
void printObat(DatabaseObat db);
void printListObat(ListObat *lo);
void freeDatabaseObat(DatabaseObat *db);

/***** PENYAKIT : DATABASE *****/
void createDatabasePenyakit(DatabasePenyakit *db);
void printPenyakit(DatabasePenyakit db);
int searchPenyakitByNama(DatabasePenyakit *dpy, const char *nama_penyakit);
int searchPenyakitDiMapById(MapObatPenyakit *map, int id_penyakit);
int searchIndeksPenyakitdiMap(MapObatPenyakit *m, int id);
void freeDatabasePenyakit(DatabasePenyakit *db);

/***** FILE EKSTERNAL : LOAD *****/
void loadUser(char *nama_folder_buka, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, Manager *manager);
void loadObat(const char *folder_name, DatabaseObat *db);
void loadPenyakit(const char *folder_name, DatabasePenyakit *db);
void loadObatPenyakit(char *folder_name, DatabaseObat *dbO, MapObatPenyakit *dbOP);
void loadConfig(const char *folderPath, Denah *d, DatabaseDokter *dbDok, DatabasePengguna *dbUser, DatabasePasien *dbPasien, DatabaseObat *dbObat, MapObatPenyakit *m, DatabasePenyakit *dpy);
void loadFiles(char *nama_folder_buka, Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabaseObat *dob, DatabasePenyakit *dpy, MapObatPenyakit *m, Manager *manager);

/***** FILE EKSTERNAL : SAVE *****/
void saveUser(DatabasePengguna *db, DatabasePasien *dp, const char *nama_folder_tutup);
void saveObat(DatabaseObat *dob, const char *nama_folder_tutup);
void savePenyakit(DatabasePenyakit *dpy, const char *nama_folder_tutup);
void saveObatPenyakit(MapObatPenyakit *dbOP, const char *nama_folder_tutup);
void saveConfig(Denah *d, DatabasePasien *dbPasien, char *nama_folder_tutup);
void saveFiles(Denah *d, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, DatabasePenyakit *dpy, DatabaseObat *dob, MapObatPenyakit *dbOP, Manager *manager);

/***** ADT LIST : FUNGSI PRIMITIF *****/
void createListObat(ListObat *l);
boolean isListObatEmpty(ListObat *l);
boolean isIdxListObatValid(ListObat *l, int idx);
void printListObat(ListObat *lo);
void insertFirstListObat(ListObat *l, Obat *val);
void insertAtListObat(ListObat *l, Obat *val, int idx);
void insertLastListObat(ListObat *l, Obat *val);
void deleteAtListObat(ListObat *l, Obat *val, int idx);
void freeListObat(ListObat *l);

/***** ADT STACK : FUNGSI PRIMITIF *****/
void createStack(Stack *s);
void copyStack(Stack in, Stack *out);
int lengthStack(Stack *s);
boolean isStackEmpty(Stack *s);
boolean isStackFull(Stack *s);
void push(Stack *s, Obat val);
void pop(Stack *s, Obat *o);
Obat peek(Stack *s);
void listToStack(ListObat *l, Stack *s);
void stacktoList(Stack *s, ListObat *l);
int compareStack(Stack *s_perut, Stack *s_obat);
void freeStack(Stack *s);

/***** ADT QUEUE : FUNGSI PRIMITIF *****/
void createQueue(Queue *q);
void freeQueue(Queue *q);
int headQueue(Queue *q);
int tailQueue(Queue *q);
boolean isQueueEmpty(Queue *q);
int sizeQueue(Queue *q);
void enqueue(Queue *q, int value);
int dequeue(Queue *q);
int indexofQueue(Queue *q, int value);
void copyQueue(Queue qIn, Queue *qOut);
void moveFirst(Queue *Q, int value);

/***** ADT MAP : FUNGSI PRIMITIF *****/
void createMapObatPenyakit(MapObatPenyakit *map);
void printMapObatPenyakit(MapObatPenyakit *map);

/***** ADT LINKED LIST : FUNGSI PRIMITIF *****/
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

#endif