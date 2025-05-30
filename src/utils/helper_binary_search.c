#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"
#include "adt.h"
#include "functioh.h"

int binarySearchIDUser(DatabasePengguna *db_pengguna, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_pengguna->pengguna[mid].id == target)
        {
            return mid;
        }
        else if (db_pengguna->pengguna[mid].id < target)
        {
            left = mid + 1;
        }
        else if (db_pengguna->pengguna[mid].id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}

int binarySearchIDPasien(DatabasePasien *db_pasien, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_pasien->pasien[mid].data->id == target)
        {
            return mid;
        }
        else if (db_pasien->pasien[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (db_pasien->pasien[mid].data->id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}

int binarySearchDokter(DatabaseDokter *db_dokter, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_dokter->dokter[mid].data->id == target)
        {
            return mid;
        }
        else if (db_dokter->dokter[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (db_dokter->dokter[mid].data->id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}