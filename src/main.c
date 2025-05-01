// // Include any necessary headers
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <math.h>
// #include "header/function.h"
// #include "header/adt.h"
// #include "header/Boolean.h"

// int main() {
//     pengguna *currentUser = NULL;
    
//     boolean login =  FALSE ; char input ='r' ;
//     printf("Apakah anda mau login?(y/n) ") ;
//     scanf("%c", &input);
//     if(input == 'y') login = TRUE ;
//     while(login){
//         help(currentUser);
//         keluarProgram(&login) ;
//     }
//     printf("Terima kasih udah menggunakan!\n") ; 

// }
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/function.h"
#include "header/adt.h"
#include "header/Boolean.h"

int main() {
    pengguna dummyManager = {"nimonsslatte", "password123", MANAGER};
    pengguna dummyDokter = {"Neroifa", "password123", DOKTER};
    pengguna dummyPasien = {"GRO", "password123", PASIEN};
    pengguna *current = NULL;

    char pilihan;
    printf("infokan role apa dawg? (m = manager, d = dokter, p = pasien, n = lom login x = keluar): ");
    scanf(" %c", &pilihan);

    if (pilihan == 'm') {
        current = &dummyManager;
    } else if (pilihan == 'd') {
        current = &dummyDokter;
    } else if (pilihan == 'p') {
        current = &dummyPasien;
    } else if (pilihan == 'n') {
        current = NULL;
    } else if (pilihan == 'x') {
        printf("Keluar program...\n");
        return 0;
    } else {
        printf("Input tidak dikenali.\n");
        return 0;
    }

    Help(current);

//kode run dari gpt hehe

    return 0;
}
