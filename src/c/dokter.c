#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createDatabaseDokter(DatabaseDokter *dd)
{
    dd->dokter = (Dokter *)malloc(sizeof(Dokter) * MAX_CAPACITY);
    dd->jumlah = 0;
    dd->kapasitas = MAX_CAPACITY;
}

void addNewDokter(DatabaseDokter *dd, Dokter dokter_baru)
{
    dokter_baru.ruang = -1;
    if (dd->jumlah >= dd->kapasitas)
    {
        dd->kapasitas *= 2;
        Dokter *slot_baru = realloc(dd->dokter, sizeof(Dokter) * dd->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        dd->dokter = slot_baru;
    }
    dd->dokter[dd->jumlah++] = dokter_baru;
}

int searchDokter(DatabaseDokter *dd, const char *username)
{
    for (int i = 0; i < dd->jumlah; i++)
    {
        if (strcmp(dd->dokter[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void freeDatabaseDokter(DatabaseDokter *dd)
{
    free(dd->dokter);
    dd->dokter = NULL;
    dd->jumlah = 0;
    dd->kapasitas = 0;
}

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
            p.id = db->jumlah + 1;
            strcpy(p.username, username);
            strcpy(p.password, password);
            strcpy(p.role, "dokter");
            addNewUser(db, p);

            Dokter dok;
            dok.data = malloc(sizeof(Pengguna));
            *(dok.data) = p;
            addNewDokter(dd, dok);
            printf("\nDokter %s berhasil ditambahkan!\n", username);
        }
    }
}

int ruanganDokter(DatabaseDokter *dd, int i)
{
    return dd->dokter[i].ruang;
}

char *ruanganDokterStr(Denah *d, DatabaseDokter *dd, int i)
{
    static char ruanganStr[20];
    int ruang = ruanganDokter(dd, i);
    if (ruang == -1)
    {
        strcpy(ruanganStr, "-");
    }
    else
    {
        int row = ruang / d->kolom;
        int col = ruang % d->kolom;
        sprintf(ruanganStr, "%c%d", 'A' + row, col + 1);
    }
    return ruanganStr;
}

char *dokterDiRuangan(Denah *d, int row, int col)
{
    return d->grid[row][col].dokter->username;
}

boolean isRuanganKosong(Denah *d, int row, int col)
{
    return (d->grid[row][col].dokter == NULL);
}

boolean isRuanganDitempatiDokterLain(Denah *d, int row, int col, const char *username)
{
    if (d->grid[row][col].dokter == NULL)
    {
        return FALSE;
    }
    return (strcmp(d->grid[row][col].dokter->username, username) != 0);
}

void assignDokter(Denah *d, DatabaseDokter *dd, Pengguna *current_user, boolean *status_login)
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
        char ruanganStr[10];
        while (getchar() != '\n')
            ;
        printf("Username: ");
        scanf("%s", username);
        printf("Ruangan: ");
        scanf("%s", ruanganStr);

        printf("\n");

        int row = ruanganStr[0] - 'A';
        int col = atoi(&ruanganStr[1]) - 1;

        if (row < 0 || row >= d->baris || col < 0 || col >= d->kolom)
        {
            printf("Ruangan tidak valid!\n");
            return;
        }

        int found = searchDokter(dd, username);
        if (found == -1)
        {
            printf("Tidak ada dokter dengan username %s!\n", username);
        }
        else
        {
            if (ruanganDokter(dd, found) != -1)
            {
                printf("Dokter %s sudah menempati ruangan %s!\n", username, ruanganDokterStr(d, dd, found));
                if (isRuanganDitempatiDokterLain(d, row, col, username))
                {
                    printf("Ruangan %s juga sudah ditempati dokter %s!\n", ruanganStr, dokterDiRuangan(d, row, col));
                }
            }
            else
            {
                if (!isRuanganKosong(d, row, col))
                {
                    printf("Dokter %s sudah menempati ruangan %s!\n", dokterDiRuangan(d, row, col), ruanganStr);
                    printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
                }
                else
                {
                    d->grid[row][col].dokter = dd->dokter[found].data;
                    dd->dokter[found].ruang = row * d->kolom + col;
                    printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, ruanganStr);
                }
            }
        }
    }
}

void ngobatin(Pengguna *current_user, Denah *denahRumahSakit, DatabaseDokter dd, DatabasePenyakit dbP, DatabasePasien *dp, MapObatPenyakit dbOP){
    if(strcmp(current_user->role, "dokter") == 0){
        printf("Dokter sedang mengobati pasien!\n");

        // 1. Check if the current user is a doctor
        if (strcmp(current_user->role, "dokter") != 0) {
            printf("Akses ditolak: Anda bukan dokter.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        // 2. Find the room where the doctor is located
        int doctorRoomRow = -1;
        int doctorRoomCol = -1;

        // Find the doctor's specific 'Dokter' struct to get their room ID
        Dokter *dokterInfo = NULL;
        for (int i = 0; i < dd.jumlah; i++) {
            if (dd.dokter[i].data->id == current_user->id) {
                dokterInfo = &dd.dokter[i];
                break;
            }
        }

        if (dokterInfo == NULL) {
            printf("Error: Data dokter tidak ditemukan.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        // Now find the room in the denah grid using the room ID from  dokterInfo
        int foundRoom = 0;
        for (int r = 0; r < denahRumahSakit->baris; r++) {
            for (int c = 0; c < denahRumahSakit->kolom; c++) {
                // Check if this room has a doctor assigned and if it's the current doctor
                if (denahRumahSakit->grid[r][c].dokter != NULL && 
                    denahRumahSakit->grid[r][c].dokter->id ==   current_user->id) { 
                    doctorRoomRow = r;
                    doctorRoomCol = c;
                    foundRoom = 1;
                    break;
                }
            }
            if (foundRoom) break;
        }

        if (!foundRoom) {
            printf("Dokter tidak berada di ruangan manapun.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        Ruangan *currentRoom = &denahRumahSakit->grid[doctorRoomRow][doctorRoomCol];

        // 3. Treat patients in the 'pasien' queue
        if (isQueueEmpty(&currentRoom->pasien)) {
            printf("Tidak ada pasien yang sedang diobati di ruangan ini.\n");
            printf("Kembali ke menu utama\n");
            return;
        }

        // Get the patient at the front of the 'pasien' queue
        int patientId = dequeue(&currentRoom->pasien);
        currentRoom->jumlah_pasien--;
        Pasien *patientdata ;

        // Dequeue and Enqueue secara fisik
        dequeue(&denahRumahSakit->grid[doctorRoomRow][doctorRoomCol].pasien) ;
        denahRumahSakit->grid[doctorRoomRow][doctorRoomCol].pasien.size-- ;
        if(!(isQueueEmpty(&denahRumahSakit->grid[doctorRoomRow][doctorRoomCol].antrian))){
            enqueue(&denahRumahSakit->grid[doctorRoomRow][doctorRoomCol].pasien, denahRumahSakit->grid[doctorRoomRow][doctorRoomCol].antrian.idxHead->infoint);
            dequeue(&denahRumahSakit->grid[doctorRoomRow][doctorRoomCol].antrian) ;
            denahRumahSakit->grid[doctorRoomRow][doctorRoomCol].pasien.size++;
            denahRumahSakit->grid[doctorRoomRow][doctorRoomCol].antrian.size-- ;
        }   

        if(patientId != IDX_UNDEFF){
            for(int i = 0 ; i < dp->jumlah ; i++){
                if(dp->pasien[i].data->id == patientId){
                    patientdata = &dp->pasien[i] ;
                }
            }
        }
        int id_penyakit = 0 ; char namaPenyakit[100] ;
        for(int i = 0 ; i < dbP.jumlah ; i++){
            if(strcmp(dbP.data[i].nama_penyakit,patientdata->riwayat_penyakit) ==0){
                id_penyakit = dbP.data[i].id_penyakit ;
                strcpy(namaPenyakit, dbP.data[i].nama_penyakit) ;
                break;
            }
        }
        for(int i = 0 ; i < dbOP.nEff ; i++){
            if(dbOP.data[i].id_penyakit == id_penyakit){
                printf("Pasien memiliki penyakit %s", namaPenyakit) ;
                printf("Obat yang harus diberikan:\n") ;
                for(int j = 0 ; j <dbOP.data[i].list_obat.jumlah ; j++){
                    printf("%d. %s\n", j+1, dbOP.data[i].list_obat.data[j].nama) ;
                }
                break ;
            }
        }
    } else{
        printf("Anda tidak memiliki akses terhadap fitur ini!\n") ;
    }
}

void printDokter(DatabaseDokter *dd)
{
    printf("+----------------------+----------+\n");
    printf("| %-20s | %-8s |\n", "Username", "Ruangan");
    printf("+----------------------+----------+\n");

    for (int i = 0; i < dd->jumlah; i++)
    {
        int ruang = dd->dokter[i].ruang;
        if (ruang == -1)
        {
            printf("| %-20s | %-8s |\n", dd->dokter[i].data->username, "-");
        }
        else
        {
            printf("| %-20s | %-8d |\n", dd->dokter[i].data->username, ruang);
        }
    }

    printf("+----------------------+----------+\n");
}
