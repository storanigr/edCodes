#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "time.txt"

// Já implementado: grava id, nome e pontos no arquivo texto
void write_time_to_file(const char *filename, int id, const char *nome, int pontos)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        perror("Erro ao abrir o arquivo para escrita");
        exit(1);
    }
    fprintf(file, "%d\n%s\n%d\n", id, nome, pontos);
    fclose(file);
}

// Já implementado: le id, nome e pontos do arquivo texto
int read_time_from_file(const char *filename, int *id, char *nome, int *pontos)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        perror("Erro ao abrir o arquivo para leitura");
        return 0;
    }
    // " %49[^\n]" pula o '\n' deixado pelo %d anterior e lê o nome até o
    // próximo '\n' -- mesma lição de leitura em cascata vista em 06_strings
    int ok = (fscanf(file, "%d %49[^\n] %d", id, nome, pontos) == 3);
    fclose(file);
    return ok;
}

// TODO: defina aqui o tipo Time com typedef struct, conforme os requisitos
// typedef struct { ... } Time;
typedef struct {
    int id;
    char nome[50];
    int pontos;
}Time;

int main()
{
    // TODO 1: aloque dinamicamente um Time (malloc) e leia id, nome e pontos
    //         do usuário (acesse os campos com o operador -> a partir do ponteiro)
    Time *t = malloc(sizeof(Time));
    printf("Entre com os dados do id: ");
    scanf(" %d ", &(t->id));
    printf("Entre com o nome do time: ");
    scanf(" %c ", &(t->nome));
    printf("Entre com os pontos: ");
    scanf(" %d ", &(t->pontos));


    // TODO 2: chame write_time_to_file(ARQUIVO, ...) passando os campos do Time
    write_time_to_file(ARQUIVO, );
    // TODO 3: libere a memória desse primeiro ponteiro (free)
    free(t);
    // TODO 4: aloque um NOVO ponteiro Time, chame read_time_from_file(ARQUIVO, ...)
    //         para preencher seus campos, e exiba os dados na tela
    
    // TODO 5: libere a memória do segundo ponteiro

    return 0;
}