#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boolean.h"
#include "adt.h"
#include "function.h"

void tambahDokter(databasePengguna *db_utama, databaseDokter *db_dokter){
    char nama_Dokter[100] ; char password[100]; boolean status_dokter = FALSE ;
    printf("Username (Tidak mengandung spasi): ") ;
    scanf("%s", &nama_Dokter) ;
    printf("Password (Tidak mengandung spasi): ") ;
    scanf("%s", &password) ;

    for(int i = 0 ; i < db_utama->jumlah ; i++){
        if(strcmp(db_utama->data[i].username, nama_Dokter) == 0){
            status_dokter = TRUE ; break ;
        }
    }

    if(status_dokter == TRUE){
        printf("Sudah ada Dokter bernama %s", nama_Dokter) ;
    }
    else{// Belum ada dokter dengan nama nama_Dokter di database 
        db_utama->jumlah++ ;
        // Inisialisasi pengguna baru kemudian dimasukkan ke database pengguna
        pengguna pengguna_baru ;
        pengguna_baru.id = db_utama->jumlah ;
        strcpy(pengguna_baru.username, nama_Dokter) ;
        strcpy(pengguna_baru.password, password) ;
        strcpy(pengguna_baru.role, "DOKTER") ;
        strcpy(pengguna_baru.riwayat_penyakit, "") ;

        AddNewUser(&db_utama, pengguna_baru) ; // cek lagi udah bener apa belum

        // Masukkan ke database dokter
        db_dokter->jumlah ;
        dokter dokter_baru ;
        dokter_baru.data = &pengguna_baru ;
        dokter_baru.ruang = -1 ;

        // Harusnya ada function yang handle pemasukan data ini ke database dokter
        


    }
    
}