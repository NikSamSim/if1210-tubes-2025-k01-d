#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boolean.h"
#include "adt.h"
#include "function.h"

void keluarProgram(DatabasePengguna *db, DatabasePasien *dp, boolean *status)
{
    if (*status == TRUE)
    {
        char simpanFile;
        while (TRUE)
        {
            printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
            scanf(" %c", &simpanFile);
            if (simpanFile == 'y' || simpanFile == 'n')
                break;
        }
        if (simpanFile == 'y')
        {
            saveUser(db, dp);
            *status = FALSE;
        }
        else
        {
            *status = FALSE;
        }
    }
    else
    {
        printf("Anda Belum Login!\n");
    }
}