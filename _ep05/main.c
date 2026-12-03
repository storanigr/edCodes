#include <stdio.h>
#include <stdlib.h>

void fusion(int *vA, int *vB, int szA, int szB, int *fAUB, int *nTotal){
    int position = 0;

    for(int i=0; i<szA; i++){
        int rep = 0;

        for(int j=0; j<position; j++){
            if(vA[i] == fAUB[j]){
                rep = 1;
            }
        }

        if(!rep){
            fAUB[position] = vA[i];
            position++;
        }
    }

    for(int i=0; i<szB; i++){
        int rep = 0;

        for(int j=0; j<position; j++){
            if(vB[i] == fAUB[j]){
                rep = 1;
            }
        }

        if(!rep){
            fAUB[position] = vB[i];
            position++;
        }
    }

    *nTotal = position;
}

int main(){
    int sizeA, sizeB, numeroTotal;
    int *vetorA, *vetorB, *fusionAUB;
    
    printf("Quantos itens o Esquadrão A coletou? ");
    scanf(" %d", &sizeA);

    vetorA = (int *)malloc(sizeA * sizeof(int));

    if(vetorA == NULL){
        printf("Falha na alocação de memória.\n");
        return 1;
    }

    printf("Digite os códigos dos itens do Esquadrão A: ");

    for(int i=0; i<sizeA; i++){
        scanf(" %d", &vetorA[i]);
    }

    printf("Quantos itens o Esquadrão B coletou? ");
    scanf(" %d", &sizeB);

    vetorB = (int *)malloc(sizeB * sizeof(int));

    if(vetorB == NULL){
        printf("Falha na alocação de memória.\n");
        free(vetorA);
        return 1;
    }

    printf("Digite os códigos dos itens do Esquadrão B: ");

    for(int i=0; i<sizeB; i++){
        scanf(" %d", &vetorB[i]);
    }

    fusionAUB = (int *)malloc((sizeA + sizeB) * sizeof(int));

    if(fusionAUB == NULL){
        printf("Falha na alocação de memória.\n");
        free(vetorA);
        free(vetorB);
        return 1;
    }

    fusion(vetorA, vetorB, sizeA, sizeB, fusionAUB, &numeroTotal);

    printf("Inventário Combinado\n");
    printf("Itens: ");

    for(int i=0; i<numeroTotal; i++){
        printf("%d ", fusionAUB[i]);
    }

    printf("\nTotal de itens únicos: %d\n", numeroTotal);

    free(vetorA);
    free(vetorB);
    free(fusionAUB);

    return 0;
}