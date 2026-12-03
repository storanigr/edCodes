#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 10

void computerPlay(int *computer){
    int luck = rand()%4+1;
    if (luck == 1 || luck == 2){
        *computer = 0;//PEDRA
    }
    else if (luck == 3){
        *computer=1; //PAPEL
    }
    else *computer=2; //TESOURA
}

void pptPVP(int *user1, int computer, int *cVh, int *cVc, int *cE){
    
    if (user1 == computer){
        *cE += 1;
    }  
    else if (user1 == 0){
        (computer == 1) ? *cVc += 1: *cVh += 1;        
    }
    else if (user1 == 1){
        (computer == 2) ? printf("USER 2 GANHOU!") : printf("USER 1 GANHOU!");
    }
    else{
        (computer == 0) ? printf("USER 2 GANHOU!") : printf("USER 1 GANHOU!");
    }    
}

int main(){
    int user1, computer, cVh = 0, cVc = 0, cE = 0;

    printf("jogador 1, escolha (0, 1, 2): ");
    scanf("%d", &user1);
    comuterPlay(&computer);
    pptPVP(&user1, &computer, &cVh, &cVc, &cE);



    return 0;
}   