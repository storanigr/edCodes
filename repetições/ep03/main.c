#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RODADAS 10

int jogadaPC() {

    int sorteio;
    sorteio = rand() % 4;

    if (sorteio == 0 || sorteio == 1) {
        return 0; 
    }
    else if (sorteio == 2) {
        return 1; 
    }
    else {
        return 2; 
    }
}

int PpT(int p1, int p2) {

    if (p1 == p2) {
        return 0;
    }
    else if ((p1 == 0 && p2 == 2) || (p1 == 1 && p2 == 0) || (p1 == 2 && p2 == 1)) {
        return 1; 
    }
    else {
        return 2; 
    }
}

int main() {

    int player, computador, resultado ,vitoriasH = 0, vitoriasPC = 0, empates = 0;
    
    srand(time(NULL));
    for (int i = 1; i <= RODADAS; i++) {
        printf("\nRODADA %d \n", i);
        printf("Escolha (0 = Pedra, 1 = Papel, 2 = Tesoura): ");
        scanf("%d", &player);

        if (player < 0 || player > 2) {
            printf("Escolha invalida!\n");
            i--;
            continue;
        }

        computador = jogadaPC();
        printf("Computador escolheu: %d\n", computador);

        resultado = PpT(player, computador);
        if (resultado == 0) {
            printf("RESULTADO: Empate\n");
            empates++;
        }
        else if (resultado == 1) {
            printf("RESULTADO: Jogador venceu\n");
            vitoriasH++;
        }
        else {
            printf("RESULTADO: Computador venceu\n");
            vitoriasPC++;
        }
    }

    printf("Vitorias do humano: %d \n", vitoriasH);
    printf("Vitorias do computador: %d \n", vitoriasPC);
    printf("Empates: %d \n", empates);

    return 0;
}