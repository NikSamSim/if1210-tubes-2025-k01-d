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
int caseInsensitiveChecker(DatabasePengguna **db_pengguna, const char *username);
void parseCSVField(char *dest, FILE *fp, char delimiter);
<<<<<<< HEAD
int randomNumber(int batas_bawah, int batas_atas);
=======
int binarySearchIdDokter(DatabaseDokter *db_dokter, int lengthArr, int target);
>>>>>>> origin/style/comments

/***** PENGGUNA : DATABASE *****/
void createDatabaseUser(DatabasePengguna *db_pengguna);
boolean isDatabaseUserEmpty(DatabasePengguna *db_pengguna);
int lastIdxUser(DatabasePengguna *db_pengguna);
void addNewUser(DatabasePengguna *db_pengguna, Pengguna p);
int searchUserByUsername(DatabasePengguna *db_pengguna, const char *username);
void lihatAkun(DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
void deleteUser(DatabasePengguna *db_pengguna, int idx);
void printDataPengguna(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien);
void freeDatabasePengguna(DatabasePengguna *db_pengguna);
;
/***** PENGGUNA : FITUR *****/
void help(Pengguna *current_user,
          Manager *manager,
          DatabaseDokter *db_pengguna_dokter,
          DatabasePasien *db_pengguna_pasien);
int hitungManager(Manager *manager);
int hitungDokter(DatabaseDokter *db_pengguna_dokter);
int hitungPasien(DatabasePasien *db_pengguna_pasien);
void loginPengguna(DatabasePengguna *db_pengguna, boolean *status_login, Pengguna *current_user);
void registerPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, boolean *status_login);
void lupaPassword(DatabasePengguna *db_pengguna, boolean *status_pengguna, Pengguna current_user);
void logout(boolean *status_login, Pengguna *current_user);
void keluarProgram(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *dob, MapObatPenyakit *db_penggunaOP, Manager *manager, boolean *status);
void lihatDenah(Denah, boolean *status_login);
void lihatDetailRuangan(Denah d, DatabasePengguna db_pengguna, boolean *status_login);

/***** PASIEN : DATABASE *****/
void createDatabasePasien(DatabasePasien *db_pasien);
void addNewPasien(DatabasePasien *db_pasien, Pasien pasien_baru);
void freeDatabasePasien(DatabasePasien *db_pasien);
int searchPasienByUsername(DatabasePasien *db_pasien, const char *username);
int searchPasienById(DatabasePasien *db_pasien, int id_pasien);
int indeksRuanganPasien(Denah *denah_rs, Pasien *current_pasien);
void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
void searchPasienInAntrian(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
void deletePasienFromDatabase(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, int indeks_pasien);
void deletePasien(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pasien *current_pasien, int indeks_pasien);

/***** PASIEN : FITUR *****/
<<<<<<< HEAD
void antrianSaya(Denah denah_rs, DatabasePasien db_pasien, Pengguna *current_user, boolean *status_login);
void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void minumPenawar(DatabasePasien *dp, Pengguna *current_user, boolean *status_login);
void daftarCheckup(Denah *d, DatabasePengguna *db, DatabasePasien *dp, Manager *manager, Pengguna *current_user, boolean *status_login);
void skipAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void cancelAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
=======
void antrianSaya(Denah denah_rs, DatabasePasien db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePengguna *db_pengguna, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void minumPenawar(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void daftarCheckup(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void skipAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
void cancelAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
>>>>>>> origin/style/comments

/***** DOKTER : DATABASE *****/
void createDatabaseDokter(DatabaseDokter *db_dokter);
void addNewDokter(DatabaseDokter *db_dokter, Pengguna p, int aura);
int ruanganDokter(DatabaseDokter *db_dokter, int i);
char *ruanganDokterStr(Denah *d, DatabaseDokter *db_dokter, int i);
int searchDokterByUsername(DatabaseDokter *db_dokter, const char *username);
int searchDokterById(DatabaseDokter *db_pengguna_dokter, int id_dokter);
int searchRuanganDokter(Denah *denah_rs, Pengguna *current_user);
void printDokter(Denah *d, DatabaseDokter *db_dokter);
void freeDatabaseDokter(DatabaseDokter *db_dokter);

/***** DOKTER : FITUR *****/
void diagnosisPasien(Denah *denahRumahSakit, DatabaseDokter *db_dokter, DatabasePasien *db_pasien, DatabasePenyakit *db_penggunaP, Pengguna *current_user, boolean *status_login);
void ngobatin(Pengguna *current_user, Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, MapObatPenyakit *m, boolean *status_login);

/***** MANAGER : FITUR *****/
<<<<<<< HEAD
void lihatSeluruhAntrian(Denah d, DatabasePengguna db, DatabasePasien dp, Pengguna *current_user);
void lihatUser(DatabasePengguna *db, DatabasePasien *dp);
void lihatPasien(DatabasePengguna *db, DatabasePasien *dp, Pengguna current_user);
void lihatDokter(DatabaseDokter *dd, Pengguna current_user);
void cariPasien(DatabasePasien *dp, Pengguna *current_user);
void cariUser(DatabasePengguna *db, DatabasePasien *dp, Pengguna *currentUser);
void cariDokter(DatabaseDokter *dd, Pengguna *currentUser);
void tambahDokter(DatabasePengguna *db, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);
void assignDokter(Denah *d, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login);
void lihatFinansial(Pengguna *current_user, boolean *status_login);
=======
void lihatSeluruhAntrian(Denah d, DatabasePengguna db_pengguna, DatabasePasien db_pasien, Pengguna *current_user);
void lihatUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void lihatPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void lihatDokter(DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
void cariPasien(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void cariUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void cariDokter(DatabaseDokter *db_dokter, Pengguna *currentUser, boolean *status_login);
void tambahDokter(DatabasePengguna *db_pengguna, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
void assignDokter(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
>>>>>>> origin/style/comments

/***** OBAT : DATABASE *****/
void createDatabaseObat(DatabaseObat *db_pengguna);
Obat getObatById(DatabaseObat *db_pengguna, int id);
void printObat(DatabaseObat db_pengguna);
void printListObat(ListObat *lo);
int searchObat(DatabaseObat *db_obat, int id_obat);
void freeDatabaseObat(DatabaseObat *db_pengguna);

/***** PENYAKIT : DATABASE *****/
void createDatabasePenyakit(DatabasePenyakit *db_pengguna);
void printPenyakit(DatabasePenyakit db_pengguna);
int searchPenyakitByNama(DatabasePenyakit *db_penyakit, const char *nama_penyakit);
int searchPenyakitDiMapById(MapObatPenyakit *map, int id_penyakit);
int searchIndeksPenyakitdiMap(MapObatPenyakit *m, int id);
void freeDatabasePenyakit(DatabasePenyakit *db_pengguna);

/***** FILE EKSTERNAL : LOAD *****/
void loadUser(char *nama_folder_buka, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Manager *manager);
void loadObat(const char *folder_name, DatabaseObat *db_pengguna);
void loadPenyakit(const char *folder_name, DatabasePenyakit *db_pengguna);
void loadObatPenyakit(char *folder_name, DatabaseObat *db_penggunaO, MapObatPenyakit *db_penggunaOP);
void loadConfig(const char *folderPath, Denah *d, DatabaseDokter *db_penggunaDok, DatabasePengguna *db_penggunaUser, DatabasePasien *db_penggunaPasien, DatabaseObat *db_penggunaObat, MapObatPenyakit *m, DatabasePenyakit *db_penyakit);
void loadFiles(char *nama_folder_buka, Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabaseObat *dob, DatabasePenyakit *db_penyakit, MapObatPenyakit *m, Manager *manager);

/***** FILE EKSTERNAL : SAVE *****/
void saveUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, const char *nama_folder_tutup);
void saveObat(DatabaseObat *dob, const char *nama_folder_tutup);
void savePenyakit(DatabasePenyakit *db_penyakit, const char *nama_folder_tutup);
void saveObatPenyakit(MapObatPenyakit *db_penggunaOP, const char *nama_folder_tutup);
void saveConfig(Denah *d, DatabasePasien *db_penggunaPasien, char *nama_folder_tutup);
void saveFiles(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *dob, MapObatPenyakit *db_penggunaOP, Manager *manager);

/***** ADT LIST : FUNGSI PRIMITIF *****/
void createListObat(ListObat *l);
boolean isListObatEmpty(ListObat *l);
boolean isIdxListObatValid(ListObat *l, int idx);
void printListObat(ListObat *lo);
void insertFirstListObat(ListObat *l, Obat val);
void insertAtListObat(ListObat *l, Obat *val, int idx);
void insertLastListObat(ListObat *l, Obat *val);
void deleteAtListObat(ListObat *l, Obat *val, int idx);
void reverseListObat(ListObat *l);
void copyListObat(ListObat l_in, ListObat *l_out);
void freeListObat(ListObat *l);

/***** ADT STACK : FUNGSI PRIMITIF *****/
void createStack(Stack *s);
int lengthStack(Stack *s);
boolean isStackEmpty(Stack *s);
boolean isStackFull(Stack *s);
void push(Stack *s, Obat val);
void pop(Stack *s, Obat *o);
Obat peek(Stack *s);
void copyStack(Stack in, Stack *out);
void reverseStack(Stack *s);
void listToStack(ListObat *l, Stack *s);
void stacktoList(Stack *s, ListObat *l);
void printStack(Stack *s);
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