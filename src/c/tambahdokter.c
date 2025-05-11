#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void tambahDokter(DatabasePengguna *db, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login)
{
    if (!(*status_login))
    {
        printf("Maaf, Anda belum login!\n");
    }
    else if (strcmp(current_user->role, "manager") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
    }
    else
    {
        char username[MAX_CAPACITY];
        char password[MAX_CAPACITY];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        int found = caseInsensitiveChecker(&db, username);
        if (found != -1)
        {
            printf("Mohon maaf, Anda tidak dapat menambahkan Dokter dengan username %s karena username telah digunakan!\n", username);
        }
        else
        {
            Pengguna p;
            memset(&p, 0, sizeof(Pengguna));
            db->jumlah++;
            p.id = db->jumlah;
            strcpy(p.username, username);
            strcpy(p.password, password);
            strcpy(p.role, "dokter");
            addNewUser(db, p);

            Dokter dok;
            dok.data = malloc(sizeof(Pengguna));
            *(dok.data) = p;
            addNewDokter(dd, dok);
            printf("Dokter %s berhasil ditambahkan!\n", username);
        }
    }
}
