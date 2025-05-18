#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

int binary_search_id(DatabasePengguna db, int lengthArr, int target){
    int left = 0 ;
    int rigth = lengthArr - 1;
    
    while(left <= rigth){
        int mid = left + (rigth - left)/2 ;

        if(db.pengguna[mid].id == target){
            return mid ;
        } else if(db.pengguna[mid].id < target){
            left = mid + 1;
        } else if(db.pengguna[mid].id > target){
            rigth = mid -1 ;
        }
    }
    return -1 ;
}
void cari_user(DatabasePengguna db, Pengguna currentUser){
    if(strcmp(currentUser.role, "manager") == 0){
        int basis_pencarian ;
        printf("Cari berdasarkan?\n") ;
        printf("1. ID\n") ;
        printf("2. Nama\n") ;
        printf("\n") ;
        printf(">>> Pilihan: ") ;
        scanf("%d", &basis_pencarian) ;
        printf("\n") ;

        // Pencarian berdasarkan ID
        if(basis_pencarian == 1){
            // Memasukkan ID pencarian dari masukan pengguna
            int ID ;
            printf(">>> Masukkan nomor ID user: ");
            scanf("%d", &ID) ;
            printf("\n") ;
            
            // Pencarian indeks dari rekaman data dimana ID_cari = ID_aktual
            int indexData = binary_search_id(db, db.jumlah, ID) ;

            // Kondisi ketika rekaman dimana ID_cari = ID_aktual
            if(indexData != -1){
                printf("Menampilkan pengguna dengan nomor ID %d...\n", ID) ;
                printf("ID  | Nama           | Role     | Penyakit\n");
                printf("----------------------------------------------\n");
                printf("%d  | %s             | %s       | %s        ", db.pengguna[indexData].id, db.pengguna[indexData].username, db.  pengguna[indexData].role, db.pengguna[indexData].riwayat_penyakit) ;
                printf("\n") ;
            } 
            // Kondisi ketika tidak ditemukan rekaman dimana ID_cari = ID_aktual
            else{
                printf("Tidak ditemukan pengguna dengan nomor ID %d\n", ID) ;
            }
        } 
        // Pencarian berdasarkan Nama
        else if(basis_pencarian == 2){
            // Pemasukan nama yang ingin dicari dari pengguna
            printf("Masukkan nama Pengguna: ");
            char nama[100] ;
            scanf("%s", nama) ;

            // Pencarian menggunakan algoritma sekuensial
            int indexCari = -1;
            for(int i = 0 ; i < db.jumlah ; i++){
                if(strcmp(nama, db.pengguna[i].username) == 0){
                    indexCari = i ;
                    break ;
                }
            }

            // Kondisi ketika ada rekaman dimana nama_cari = nama_rekaman
            if(indexCari != -1){
                printf("Menampilkan pengguna dengan nama %s\n", nama) ;
                printf("ID  | Nama           | Role     | Penyakit\n");
                printf("----------------------------------------------\n");
                printf("%d  | %s             | %s       | %s        ", db.pengguna[indexCari].id, db.pengguna[indexCari].username, db.  pengguna[indexCari].role, db.pengguna[indexCari].riwayat_penyakit) ;
                printf("\n") ;

            }
            // Kondisi ketika tidak ada rekaman dimana nama_cari = nama_rekaman
            else{
                printf("Tidak ditemukan pengguna dengan nama %s\n", nama) ;
            }
        }
    }else{
        printf("MAAF, ANDA TIDAK PUNYA AKSES!\n") ;
    }
}