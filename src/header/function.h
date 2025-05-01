#ifndef FUNCTION_H
#define FUNCTION_H
#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include "adt.h"
#include "Boolean.h"

void lupapassword(databasePengguna *db);
/* I.S. */
void keluarProgram(boolean *status) ;
/* I.S. Terbaca status login user di sistem. status = 0 --> logout dan status = 1 --> login
        */

void lupaPassword(databasePengguna *db);
#endif