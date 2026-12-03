/*
60. Leia um conjunto de valores reais armazenando-os em um vetor. 
O final da leitura deve ocorrerquando um valor negativo for dado como entrada. 
Em seguida, calcule a média do vetor e mostre-a na tela. Na linha seguinte, 
imprima todos elementos maiores que a média.
Exemplo de execução
Digite os valores reais (insira um valor negativo para encerrar):
5.5
7.2
4.8
-1
Média dos valores: 5.83
Valores maiores que a média:
7.2 
*/
#include <stdio.h>
#define MAX 20

float f_vetor(float media, float soma){
    int vetor[MAX];
    int i = 0;
    float media, soma;
    
    do {
        scanf("%d Digite o número: ", &vetor[i]);
        soma += vetor[i];
        i+=1;
    } while (vetor[i] != -1 && i < vetor[MAX]);
    media = soma/i;

    return media;
}

int main(){
    float media;
    
    printf("A média é: %.2f", &media);

    return 0;

}