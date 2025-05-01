#ifndef FUNCTION_H
#define FUNCTION_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "Boolean.h"

#define MAX_PENYAKIT 100

void CreateDatabase(DatabasePengguna *db);

void AddNewUser(DatabasePengguna *db, Pengguna pengguna_baru);

int SearchUser(DatabasePengguna *db, const char *username);

void CreateDatabasePasien(DatabasePasien *dp);

void LoadUsers(const char *nama_file, DatabasePengguna *pengguna, DatabasePasien *pasien);

void Login(DatabasePengguna *db, int *status_login);

void keluarProgram(boolean *status);
/* I.S. Terbaca status login user di sistem. status = 0 --> logout dan status = 1 --> login
 */
#endif