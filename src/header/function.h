#ifndef FUNCTION_H
#define FUNCTION_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "Boolean.h"

#define MAX_PENYAKIT 100

void CreateDatabase(databasePengguna *db);
void AddNewUser(databasePengguna *db, Pengguna *p);
void LoadUser(databasePengguna *db);
void Login(databasePengguna *db, int *status_login);

/* I.S. Terbaca status login user di sistem. status = 0 --> logout dan status = 1 --> login
 */
#endif