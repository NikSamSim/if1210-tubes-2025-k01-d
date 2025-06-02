#ifndef FUNCTION_H
#define FUNCTION_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"

#define MAX_PENYAKIT 100

/* *** ADT Dokter *** */
void createDatabaseDokter(DatabaseDokter *db_dokter);
void addNewDokter(DatabaseDokter *db_dokter, Pengguna *p, int aura);
int ruanganDokter(DatabaseDokter *db_dokter, int i);
char *ruanganDokterStr(Denah *d, DatabaseDokter *db_dokter, int i);
int searchDokterByUsername(DatabaseDokter *db_dokter, const char *username);
int searchDokterById(DatabaseDokter *db_dokter, int id_dokter);
int searchRuanganDokter(Denah *denah_rs, Pengguna *current_user);
void freeDatabaseDokter(DatabaseDokter *db_dokter);

/* *** ADT LinkedList *** */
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

/* *** ADT ListObat *** */
void createListObat(ListObat *l);
boolean isListObatEmpty(ListObat *l);
boolean isIdxListObatValid(ListObat *l, int idx);
void insertFirstListObat(ListObat *l, Obat val);
void insertAtListObat(ListObat *l, Obat val, int idx);
void insertLastListObat(ListObat *l, Obat val);
void deleteFirstListObat(ListObat *l);
void deleteAtListObat(ListObat *l, Obat *val, int idx);
void copyListObat(ListObat l_in, ListObat *l_out);
void freeListObat(ListObat *l);

/* *** ADT MapObatPenyakit *** */
void createMapObatPenyakit(MapObatPenyakit *map);
void freeMapObatPenyakit(MapObatPenyakit *m);

/* *** ADT Obat *** */
void createDatabaseObat(DatabaseObat *db_obat);
void addObat(DatabaseObat *db_obat, Obat obat);
Obat getObatById(DatabaseObat *db_obat, int id);
int searchObat(DatabaseObat *db_obat, int id_obat);
void freeDatabaseObat(DatabaseObat *db_obat);

/* *** ADT Pasien *** */
void createDatabasePasien(DatabasePasien *db_pasien);
void addNewPasien(DatabasePasien *db_pasien, Pasien pasien_baru);
int searchPasienByUsername(DatabasePasien *db_pasien, const char *username);
int searchPasienById(DatabasePasien *db_pasien, int id_pasien);
int ruanganPasienTerdepan(Denah *denah_rs, Pasien *current_pasien);
void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
void searchPasienInAntrian(Denah denah_rs, DatabasePasien *db_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
void deletePasienFromDatabase(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, const int indeks_pasien);
void deletePasien(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pasien *current_pasien, const int indeks_pasien);
void freeRiwayatPenyakit(Pasien *pasien);
void resetDataPasien(Pasien *pasien);
void freeDatabasePasien(DatabasePasien *db_pasien);

/* *** ADT Penyakit *** */
void createDatabasePenyakit(DatabasePenyakit *db_penyakit);
int searchPenyakitByNama(DatabasePenyakit *db_penyakit, const char *nama_penyakit);
int searchPenyakitDiMapById(MapObatPenyakit *map, int id_penyakit);
int searchIndeksPenyakitdiMap(MapObatPenyakit *m, int id);
void freeDatabasePenyakit(DatabasePenyakit *db_penyakit);

/* *** ADT Queue *** */
void createQueue(Queue *q);
void freeQueue(Queue *q);
int headQueue(Queue *q);
int tailQueue(Queue *q);
boolean isQueueEmpty(Queue *q);
int sizeQueue(Queue *q);
void enqueue(Queue *q, int value);
int dequeue(Queue *q);
int indexofQueue(Queue *q, int value);
void copyQueue(Queue q_in, Queue *q_out);
void moveFirst(Queue *Q, int value);

/* *** ADT Stack *** */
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
int compareStack(Stack *s_perut, Stack *s_obat);
void freeStack(Stack *s);

/* *** ADT User *** */
void createDatabaseUser(DatabasePengguna *db_pengguna);
boolean isDatabaseUserEmpty(DatabasePengguna *db_pengguna);
int lastIdxUser(DatabasePengguna *db_pengguna);
void addNewUser(DatabasePengguna *db_pengguna, Pengguna p);
int searchUserByUsername(DatabasePengguna *db_pengguna, const char *username);
void deleteUser(DatabasePengguna *db_pengguna, int idx);
void freeDatabasePengguna(DatabasePengguna *db_pengguna);

/* *** Modul Antrian Pasien *** */
void antrianSaya(Denah denah_rs, DatabasePasien db_pasien, Pengguna *current_user, boolean *status_login);
void skipAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void cancelAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);

/* *** Modul Cari Database *** */
void cariPasien(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void cariUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void cariDokter(DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);

/* *** Modul Doctor Management *** */
void tambahDokter(DatabasePengguna *db_pengguna, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
void assignDokter(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);

/* *** Modul Denah *** */
void lihatDenah(Denah d, boolean *status_login);
void lihatDetailRuangan(Denah d, DatabasePengguna db_pengguna, boolean *status_login);
void lihatSeluruhAntrian(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void ubahDenah(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
void pindahDokter(Denah *d, Pengguna *current_user, boolean *status_login);

/* *** Modul Exit *** */
void keluarProgram(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *db_obat, MapObatPenyakit *map_obat_penyakit, Manager *manager, boolean *status);

/* *** Modul File External *** */
void loadUser(char *nama_folder_buka, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Manager *manager);
void saveUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, const char *nama_folder_tutup);
void loadObat(const char *folder_name, DatabaseObat *db_obat);
void saveObat(DatabaseObat *dob, const char *nama_folder_tutup);
void loadPenyakit(const char *folder_name, DatabasePenyakit *db_pengguna);
void savePenyakit(DatabasePenyakit *db_penyakit, const char *nama_folder_tutup);
void loadObatPenyakit(char *folder_name, DatabaseObat *db_obat, MapObatPenyakit *map_obat_penyakit);
void saveObatPenyakit(MapObatPenyakit *map_obat_penyakit, const char *nama_folder_tutup);
void loadConfig(const char *folder_path, Denah *d, DatabaseDokter *db_dokter, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseObat *db_obat, MapObatPenyakit *m, DatabasePenyakit *db_penyakit);
void saveConfig(Denah *d, DatabasePasien *db_pasien, char *nama_folder_tutup);
void loadFiles(char *nama_folder_buka, Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabaseObat *dob, DatabasePenyakit *db_penyakit, MapObatPenyakit *m, Manager *manager);
void saveFiles(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *db_obat, MapObatPenyakit *map_obat_penyakit, Manager *manager);

/* *** Modul Finance *** */
unsigned int nextRandom();
int randomNumber(int batas_bawah, int batas_atas);
void lihatDompet(Pengguna *current_user, boolean *status_login);
void lihatFinansial(Pengguna *current_user, Manager *manager, boolean *status_login);
void gachaGaming(Pengguna *current_user, boolean *status_login);
void pembayaranCheckup(Dokter *dokter, Manager *manager, Pengguna *current_user);

/* *** Modul Interface *** */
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

/* *** Modul Lihat Database *** */
void lihatUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void lihatPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void lihatDokter(DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);

/* *** Modul Obat Pasien *** */
void ngobatin(Pengguna *current_user, Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, MapObatPenyakit *m, boolean *status_login);
void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePengguna *db_pengguna, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
void minumPenawar(DatabasePasien *db_pasien, DatabasePenyakit *db_penyakit, MapObatPenyakit *m, Pengguna *current_user, boolean *status_login);
void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);

/* *** Modul Pemeriksaan Pasien *** */
void daftarCheckup(Denah *d, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Pengguna *current_user, Manager *manager, boolean *status_login);
void diagnosisPasien(Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePasien *db_pasien, DatabasePenyakit *db_penyakit, Pengguna *current_user, boolean *status_login);

/* *** Modul User Management *** */
void lihatAkun(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
void loginPengguna(DatabasePengguna *db_pengguna, boolean *status_login, Pengguna *current_user);
void registerPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, boolean *status_login);
void lupaPassword(DatabasePengguna *db_pengguna, boolean *status_pengguna, Pengguna current_user);
void help(Pengguna *current_user,
          Manager *manager,
          DatabaseDokter *db_dokter,
          DatabasePasien *db_pasien);
int hitungManager(Manager *manager);
int hitungDokter(DatabaseDokter *db_dokter);
int hitungPasien(DatabasePasien *db_pasien);
void logout(boolean *status_login, Pengguna *current_user);

/* *** Modul Utils *** */
void clearInputBuffer();
boolean validasiAkses(Pengguna *current_user, boolean *status_login, const char *role);
void toLower(char *s);
int caseInsensitiveChecker(DatabasePengguna **db_pengguna, const char *username);
void parseCSVField(char *dest, FILE *fp, char delimiter);

#endif