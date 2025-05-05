#include <stdio.h>
#include "adt.h" 
#include "boolean.h"

void Logout(boolean *status_login, Pengguna *current_user)
{
    printf(">>> LOGOUT\n");
    
    if (*status_login == TRUE)
    {
        // Logout erhasil
        *status_login = FALSE;
        current_user->id = 0 ;
        strcpy(current_user->password, "") ;
        strcpy(current_user->riwayat_penyakit, "") ;
        strcpy(current_user->role, "") ;
        strcpy(current_user->username, "") ;
        printf("Sampai jumpa!\n");
    }
    else
    {
        // Gagal logout karena belum login
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    }
}
