#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

char *ParsingBuffer(const char *buffer)
{
    static char token[MAX_SIZE];
    const char *ptr = buffer;
    int idx_token = 0;

    while (*ptr != '\0' && *ptr != ';')
    {
        token[idx_token++] = *ptr;
        if (idx_token >= MAX_SIZE - 1)
        {
            token[MAX_SIZE - 1] = '\0';
            break;
        }
        ptr++;
    }

    token[idx_token] = '\0';

    return (*ptr == ';') ? token : NULL;
}

void LoadUsers(const char *nama_file, DatabasePengguna *pengguna, DatabasePasien *pasien)
{
    FILE *file = fopen(nama_file, "r");
    if (file == NULL)
    {
        printf("File %s tidak ditemukan.\n", nama_file);
        return;
    }

    char buffer[MAX_CAPACITY];
    int isHeader = 1;
    int count = 0;
    int count_pasien = 0;

    pengguna->data = malloc(sizeof(Pengguna) * MAX_CAPACITY);
    pasien->data = malloc(sizeof(Pasien) * MAX_CAPACITY);

    while (fgets(buffer, sizeof(buffer), file))
    {
        if (isHeader)
        {
            isHeader = 0;
            continue;
        }

        char *token = ParsingBuffer(buffer);

        if (token != NULL)
        {
            pengguna->data[count].id = atoi(token);

            token = ParsingBuffer(buffer);
            strcpy(pengguna->data[count].username, token);

            token = ParsingBuffer(buffer);
            strcpy(pengguna->data[count].password, token);

            token = ParsingBuffer(buffer);
            strcpy(pengguna->data[count].role, token);

            if (strcmp(token, "Pasien") == 0)
            {
                if (count_pasien >= MAX_CAPACITY)
                {
                    pasien->kapasitas *= 2;
                    pasien->data = realloc(pasien->data, sizeof(Pasien) * pasien->kapasitas);
                }

                pasien->data[count_pasien].p = &pengguna->data[count];

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.suhu_tubuh = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.tekanan_darah_sistolik = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.tekanan_darah_diastolik = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.detak_jantung = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.saturasi_oksigen = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.kadar_gula_darah = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.berat_badan = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.tinggi_badan = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.kadar_kolesterol = atof(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.kadar_kolestrol_ldl = atoi(token);

                token = ParsingBuffer(buffer);
                pasien->data[count_pasien].kesehatan.trombosit = atoi(token);

                count_pasien++;
            }
            count++;
        }
    }

    fclose(file);
}