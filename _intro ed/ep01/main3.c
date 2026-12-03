#include <stdio.h>

int main(){
    int user1, user2;

    printf("jogador 1, escolha (0, 1, 2): ");
    scanf("%d", &user1);
    printf("jogador 2, escolha (0, 1, 2): ");
    scanf("%d", &user2);

    if (user1 == user2){
        printf("EMPATOU");
    }  
    else if (user1 == 0){
        (user2 == 1) ? printf("USER 2 GANHOU!") : printf("USER 1 GANHOU!");        
    }
    else if (user1 == 1){
        (user2 == 2) ? printf("USER 2 GANHOU!") : printf("USER 1 GANHOU!");
    }
    else{
        (user2 == 0) ? printf("USER 2 GANHOU!") : printf("USER 1 GANHOU!");
    }

    return 0;
}   