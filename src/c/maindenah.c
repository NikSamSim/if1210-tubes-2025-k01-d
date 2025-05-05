// Include any necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "header/function.h"
#include "header/adt.h"
#include "header/Boolean.h"

int main() {
    DatabasePengguna dbUser;
    DatabaseDokter dbDok;
    Denah d;

    muatUserCSV(&dbUser, "file/user.csv");
    muatDokterDariUser(&dbUser, &dbDok);
    muatDenahDariConfig("file/config.txt", &d, &dbDok, &dbUser);

    //lihatDenah(d);

    char input[10];
    while (1) {
        printf(">>> ");
        scanf("%s", input);
        if (strcmp(input, "EXIT") == 0) break;
        else if (strcmp(input, "LIHAT_DENAH") == 0) {
            lihatDenah(d);
        }
        else if (strncmp(input, "LIHAT_RUANGAN", 13) == 0) {
            char kode[5];
            scanf("%s", kode);
            lihatDetailRuangan(d, dbUser, kode);
        }
        else {
            printf("Perintah tidak dikenali.\n");
        }
    }
    return 0;
}