#include <stdio.h>
#include "adt.h" 

void Logout(int *status_login)
{
    printf(">>> LOGOUT\n");
    
    if (*status_login == 1)
    {
        // Logout berhasil
        *status_login = 0;
        printf("Sampai jumpa!\n");
    }
    else
    {
        // Gagal logout karena belum login
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    }
}
