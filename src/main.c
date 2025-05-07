#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    Denah d;
    boolean status_login = FALSE;
    boolean status_program = TRUE ;

    createDatabaseUser(&db);
    createDatabasePasien(&dp);
    createDatabaseDokter(&dd);

    loadUser(nama_folder_buka, &db, &dp, &dd, &manager);
    muatDenahDariConfig("file/config.txt", &d, &dd, &db);

    char perintah[20];
    printf(">>> ");
    scanf("%s", perintah);

    while (status_program)
    {
        if(strcmp(perintah, "LOGIN") == 0){
            loginPengguna(&db, &status_login, &current_user); 
        }
        else if(strcmp(perintah, "REGISTER") == 0){
            registerPasien(&db, &status_login) ;
        }
        else if(strcmp(perintah, "LOGOUT") == 0){
            Logout(&status_login, &current_user) ;
        }
        else if(strcmp(perintah, "LUPA_PASSWORD") == 0){
            lupaPassword(&db) ;
        }
        else if(strcmp(perintah, "HELP") == 0){
            Help(&current_user, &db);
        }
        else if(strcmp(perintah, "LIHAT_DENAH") == 0){
            lihatDenah(d) ;
        }
        else if(strcmp(perintah, "LIHAT_RUANGAN") == 0){
            char kode[10] = "" ;
            scanf("%s", kode) ;
            lihatDetailRuangan(d, db, kode) ;
        }
        else if (strcmp(perintah, "SAVE") == 0)
        {
            saveUser(&db, &dp);
        }
        else if(strcmp(perintah, "EXIT") == 0){
            keluarProgram(&db, &dp, &status_program) ;
            break ;
        }
        else if(strcmp(perintah, "PRINT") == 0){
            for(int i = 0 ; i < db.jumlah ; i++){
                printf("%d %s %s\n", db.pengguna[i].id, db.pengguna[i].username, db.pengguna[i].password) ;
            }
        }
        else
        {
            printf("Perintah tidak dikenali.\n");
        }
        printf(">>> ") ;
        scanf("%s", perintah);
    }


    printf("%d, %s, %s\n", current_user.id, current_user.username, current_user.password);


    return 0;
}
