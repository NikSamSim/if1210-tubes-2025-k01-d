#ifndef FUNCTION_H
#define FUNCTION_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "Boolean.h"

#define MAX_PENYAKIT 100

void CreateDatabase(databasePengguna *db);
void AddNewUser(databasePengguna *db, Pengguna p);
int SearchUser(databasePengguna *db, const char *username);

void LoadUser(databasePengguna *db);
void SaveUser(databasePengguna *users);

void Login(databasePengguna *db, int *status_login);
void Register(databasePengguna *db);

/* I.S. Terbaca status login user di sistem. status = 0 --> logout dan status = 1 --> login
        */

void lupaPassword(databasePengguna *db);
void tambahDokter(databasePengguna *db_utama, databaseDokter *db_dokter)
#endif