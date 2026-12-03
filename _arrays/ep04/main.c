#include <stdio.h>

int main() {

    int distancias[5][5] = {
        {0, 10, 7, 15, 50},
        {10, 0, 15, 8, 45},
        {7, 15, 0, 20, 55},
        {15, 8, 20, 0, 40},
        {50, 45, 55, 40, 0}
    };

    char cidades[5][20] = {
        "Vitoria",
        "Vila Velha",
        "Cariacica",
        "Serra",
        "Guarapari"
    };

    int quantidade;
    int circuito[100];
    int distanciaTotal = 0;

    printf("Digite o numero de cidades no circuito: ");
    scanf("%d", &quantidade);

    printf("Digite o circuito como uma sequencia de indices: ");

    for (int i = 0; i < quantidade; i++) {
        scanf("%d", &circuito[i]);
    }

    printf("Circuito: ");

    for (int i = 0; i < quantidade; i++) {

        printf("%s", cidades[circuito[i]]);

        if (i < quantidade - 1) {
            printf(" -> ");
        }
    }

    for (int i = 0; i < quantidade - 1; i++) {
        distanciaTotal = distanciaTotal +
                         distancias[circuito[i]][circuito[i + 1]];
    }

    printf("\nDistancia total percorrida: %d km\n", distanciaTotal);

    return 0;
}