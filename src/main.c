// Include any necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "header/function.h"
#include "header/adt.h"
#include "header/Boolean.h"

int main()
{
    databasePengguna db;
    int status_login = 0;

    CreateDatabase(&db);
    LoadUser(&db);

    printf("Data Pengguna:\n");
    for (int i = 0; i < db.jumlah; ++i)
    {
        printf("%d | %s | %s\n", db.data[i].id, db.data[i].username, db.data[i].password);
    }
}