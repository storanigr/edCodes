#include <stdio.h>

void PpT(int p1, int p2){
    if (p1 == p2){
       printf("RESULTADO: Empate\n");
    }
    else if ((p1 == 0 && p2 == 2) || (p1 == 1 && p2 == 0) || (p1 == 2 && p2 == 1)) {
        printf("RESULTADO: Jogador 1 venceu\n");
    }
    else {
        printf("RESULTADO: Jogador 2 venceu\n");
    }
}

int main(){
    int player1;
    int player2;

    printf("jogador 1, escolha (0, 1, 2): ");
    scanf("%d", &player1);
    printf("jogador 2, escolha (0, 1, 2): ");
    scanf("%d", &player2);

    if((player1 >= 0 && player1 <= 2) && (player2 >= 0 && player2 <= 2)){
        PpT(player1, player2);
    }
    else {
        printf("Algum jogador escolheu um número errado\n");
    }
}