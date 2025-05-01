// Include any necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "header/function.h"
#include "header/adt.h"
#include "header/Boolean.h"

int main() {
    pengguna *currentUser = NULL;
    
    boolean login =  FALSE ; char input ='r' ;
    printf("Apakah anda mau login?(y/n) ") ;
    scanf("%c", &input);
    if(input == 'y') login = TRUE ;
    while(login){
        help(currentUser);
        keluarProgram(&login) ;
    }
    printf("Terima kasih udah menggunakan!\n") ; 

}
