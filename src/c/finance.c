

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

int seed = 7;
#define m 5
#define a 3
#define c 3
#define noOfRandomNums 10

unsigned int nextRandom()
{
    seed = ((a * seed) + c) % m;
    return (unsigned int)seed;
}

int randomNumber(int batas_bawah, int batas_atas)
{
    if (batas_bawah > batas_atas)
    {
        int temp = batas_bawah;
        batas_bawah = batas_atas;
        batas_atas = temp;
    }

    unsigned int r = nextRandom();
    return batas_bawah + (r % (batas_atas - batas_bawah + 1));
}

void lihatDompet(Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "manager") == 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    printf("Banarich milik Anda saat ini adalah %d Banarich.\n", current_user->banarich);
}

void lihatFinansial(Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    printf("Banarich milik rumah sakit saat ini adalah %d Banarich.\n", current_user->banarich);
}

void gachaGaming(Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "pasien"))
    {
        return;
    }

    int r = randomNumber(5, 20);
    current_user->banarich += r;
    printf("Mesin Gacha X 2.0 Alpha mengeluarkan %d Banarich.\n", r);
}