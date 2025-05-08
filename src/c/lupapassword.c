#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "function.h"
#include "Boolean.h"
#include "adt.h"

void lupaPassword(DatabasePengguna *db, boolean *status_pengguna) {
    if(*status_pengguna == TRUE){
        char username[100], kode_unik[200];
    printf("Username: ");
    scanf("%s", username);
    printf("Kode Unik: ");
    scanf("%s", kode_unik);

    int index_pengguna = -1;
    for (int i = 0; i < db->kapasitas; i++) {
        if (strcmp(db->pengguna[i].username, username) == 0) {
            index_pengguna = i;
            break;
        }
    }

    if (index_pengguna == -1) {
        printf("Username tidak terdaftar!\n");
        return;
    }

    // Buat RLE
    int len = strlen(username);
    char *rle_result = (char *)malloc(2 * len + 1); // max RLE size
    if (!rle_result) {
        fprintf(stderr, "Memory allocation failed.\n");
        return;
    }

    int count, pos = 0;
    for (int i = 0; i < len; i++) {
        count = 1;
        while (i < len - 1 && username[i] == username[i + 1]) {
            count++;
            i++;
        }
        if (count == 1)
            pos += sprintf(rle_result + pos, "%c", username[i]);
        else
            pos += sprintf(rle_result + pos, "%d%c", count, username[i]);
    }
    rle_result[pos] = '\0';

    if (strcmp(rle_result, kode_unik) == 0) {
        printf("Halo %s %s, silahkan daftarkan ulang password anda!\n",
               db->pengguna[index_pengguna].role,
               db->pengguna[index_pengguna].username);
        printf("Password Baru: ");
        scanf("%s", db->pengguna[index_pengguna].password);
    } else {
        printf("Kode unik salah!\n");
    }

    free(rle_result);
    } else{
        printf("Anda belum Login! silahkan login terlebih dahulu untuk mengganti Password\n") ;
    }
    
}

