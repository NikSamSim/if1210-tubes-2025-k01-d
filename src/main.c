// Include any necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "header/function.h"
#include "header/adt.h"
#include "header/boolean.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("\nTidak ada nama folder yang diberikan!\n");
        printf("Usage : ./main <<nama_folder>>\n");
        return 1;
    }

    char *nama_folder_buka = argv[1];
    DatabasePengguna db;
    DatabasePasien dp;
    DatabaseDokter dd;
    Manager manager;
    Pengguna current_user;
    boolean status_login = FALSE;

    createDatabaseUser(&db);
    createDatabasePasien(&dp);
    createDatabaseDokter(&dd);

    loadUser(nama_folder_buka, &db, &dp, &dd, &manager);

    char perintah[20];
    printf(">>> ");
    scanf("%s", perintah);

    while (strcmp(perintah, "EXIT") != 0)
    {
        if (status_login == FALSE)
        {
            if (strcmp(perintah, "LOGIN") == 0)
            {
                loginPengguna(&db, &status_login, &current_user);
            }
            else if (strcmp(perintah, "REGISTER") == 0)
            {
                registerPasien(&db);
            }
            else if (strcmp(perintah, "HELP") == 0)
            {
            }
        }

        printf(">>> ");
        scanf("%s", perintah);
    }

    saveUser(&db, &dp);

    return 0;
}
