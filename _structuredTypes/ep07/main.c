#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "time.txt"

void write_time_to_file(const char *filename, int id, const char *nome, int pontos){
    FILE *file = fopen(filename, "w");
    if (file == NULL){
        perror("Erro ao abrir o arquivo para escrita");
        exit(1);
    }

    fprintf(file, "%d\n%s\n%d\n", id, nome, pontos);
    fclose(file);
}


int read_time_from_file(const char *filename, int *id, char *nome, int *pontos){
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        perror("Erro ao abrir o arquivo para leitura");
        return 0;
    }

    int ok = (fscanf(file, "%d %49[^\n] %d", id, nome, pontos) == 3);

    fclose(file);

    return ok;
}

typedef struct{
    int id;
    char nome[50];
    int pontos;
} Time;

int main()
{
    Time *t = malloc(sizeof(Time));

    if (t == NULL){
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    printf("Cadastro de um novo time\n");
    printf("-------------------------\n");

    printf("ID do time: ");
    scanf("%d", &(t->id));

    printf("Nome do time: ");
    scanf(" %49[^\n]", t->nome);

    printf("Pontos: ");
    scanf("%d", &(t->pontos));

    write_time_to_file(ARQUIVO, t->id, t->nome, t->pontos);

    printf("\nTime salvo em time.txt.\n");

    free(t);

    Time *t2 = malloc(sizeof(Time));

    if (t2 == NULL){
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    printf("\nLendo os dados gravados em time.txt...\n");

    if (read_time_from_file(ARQUIVO, &(t2->id), t2->nome, &(t2->pontos))){
        printf("\nTime carregado do arquivo:\n");
        printf("ID: %d\n", t2->id);
        printf("Nome: %s\n", t2->nome);
        printf("Pontos: %d\n", t2->pontos);
    }

    free(t2);

    return 0;
}