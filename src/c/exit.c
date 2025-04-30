#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "function.h"
#include "Boolean.h"
#include "adt.h"

void exit(boolean *status){
    if(status == TRUE){
        char simpanFile ;
        scanf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) %c", &simpanFile) ;
        while(simpanFile != 'y' && simpanFile != 'Y' && simpanFile != 'n' && simpanFile != 'N'){
            scanf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) %c", &simpanFile) ;
        }
        if (simpanFile == 'y'){
            save() ;
            *status = FALSE ;
        } else {
            *status = FALSE ;
        }
    }else{
        printf("Anda Belum Login!\n") ;
    }
}