#include <stdio.h>

int main() {
    
    int player1;
    int player2;

    printf("jogador 1, escolha (0, 1, 2): ");
    scanf("%d", &player1);
    printf("jogador 2, escolha (0, 1, 2): ");
    scanf("%d", &player2);

    if ((player1 == 0 || player1 == 1 || player1 == 2) && (player2 == 0 || player2 == 1 || player2 == 2)) {
        if (player1 == player2) {
            printf("RESULTADO: Empate\n");
        }
        else{
            switch (player1) {
                case 0: if (player2 == 1){
                    printf("RESULTADO: Jogador 2 venceu\n");
                } 
                else if(player2 == 2){
                    printf("RESULTADO: Jogador 1 venceu\n");
                } 
                break;
                case 1: if (player2 == 0){
                    printf("RESULTADO: Jogador 1 venceu\n");
                } 
                else if(player2 == 2){
                    printf("RESULTADO: Jogador 2 venceu\n");
                }
                break;
                case 2: if(player2 == 0){
                    printf("RESULTADO: Jogador 2 venceu\n");
                }
                else if(player2 == 1){
                    printf("RESULTADO: Jogador 1 venceu\n");
                }
                break;
            }
        }        
    } 
    else {
        printf("Algum jogador escolheu um número errado\n");
    }

    return 0;
}