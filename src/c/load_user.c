#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void LoadUser(databasePengguna *db)
{
    FILE *file = fopen("file/user.csv", "r");
    if (file == NULL)
    {
        printf("File user.csv tidak ditemukan.\n");
        return;
    }

    char buffer[1024];
    fgets(buffer, sizeof(buffer), file);

    while (fgets(buffer, sizeof(buffer), file))
    {
        Pengguna user;
        memset(&user, 0, sizeof(Pengguna));

        int i = 0, field = 0, j = 0;
        char temp[256];
        for (int k = 0;; k++)
        {
            char c = buffer[k];
            if (c == ',' || c == '\n' || c == '\0')
            {
                temp[j] = '\0';
                switch (field)
                {
                case 0:
                    user.id = atoi(temp);
                    break;
                case 1:
                    strcpy(user.username, temp);
                    break;
                case 2:
                    strcpy(user.password, temp);
                    break;
                case 3:
                    strcpy(user.role, temp);
                    break;
                case 4:
                    strcpy(user.riwayat_penyakit, temp);
                    break;
                case 5:
                    user.suhu_tubuh = atof(temp);
                    break;
                case 6:
                    user.tekanan_darah_sistolik = atoi(temp);
                    break;
                case 7:
                    user.tekanan_darah_diastolik = atoi(temp);
                    break;
                case 8:
                    user.detak_jantung = atoi(temp);
                    break;
                case 9:
                    user.saturasi_oksigen = atof(temp);
                    break;
                case 10:
                    user.kadar_gula_darah = atoi(temp);
                    break;
                case 11:
                    user.berat_badan = atof(temp);
                    break;
                case 12:
                    user.tinggi_badan = atoi(temp);
                    break;
                case 13:
                    user.kadar_kolesterol = atoi(temp);
                    break;
                case 14:
                    user.kadar_kolestrol_ldl = atoi(temp);
                    break;
                case 15:
                    user.trombosit = atoi(temp);
                    break;
                }
                field++;
                j = 0;

                if (c == '\n' || c == '\0')
                    break;
            }
            else
            {
                if (j < 255)
                    temp[j++] = c;
            }
        }
        printf("Parsed user: %d, %s, %s\n", user.id, user.username, user.password);
        AddNewUser(db, user);
    }

    fclose(file);
}
