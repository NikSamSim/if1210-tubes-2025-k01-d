/* File     : manager.h */
/* Deskripsi: ADT Manager yang menyimpan data Pengguna */
/* ADT ini hanya membungkus data Pengguna sebagai atribut */

#ifndef MANAGER_H
#define MANAGER_H

#include "boolean.h"
#include "adt/list_User/list_User.h"

/* Definisi tipe data Manager */
typedef struct
{
    Pengguna data;
} Manager;

#endif
