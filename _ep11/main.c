#include "queue.h"
#include <stdio.h>

// TODO: read events.txt and handle the commands C, A and F. Use only the
// functions of queue.h to handle the queues.
 
#define CHECKOUTS 3
 
// Retorna o caixa ABERTO de menor fila (empate: menor número).
// Como o evento F nunca fecha o último caixa aberto, sempre existe um.
static int shortest_queue(Queue *q[], int open[]) {
    int best = -1;
    for (int i = 0; i < CHECKOUTS; i++)
        if (open[i] && (best == -1 || q_size(q[i]) < q_size(q[best])))
            best = i;
    return best;
}
 
// Evento C: o cliente entra na fila mais curta.
static void arrive(Queue *q[], int open[], int ticket) {
    int c = shortest_queue(q, open);
    q_enqueue(q[c], ticket);
    printf("Cliente %d -> caixa %d\n", ticket, c);
}
 
// Evento A: cada caixa aberto atende o primeiro da sua fila.
static void serve(Queue *q[], int open[]) {
    for (int i = 0; i < CHECKOUTS; i++) {
        if (!open[i])
            continue;
        if (q_size(q[i]) == 0)
            printf("Caixa %d sem clientes\n", i);
        else
            printf("Caixa %d atende %d\n", i, q_dequeue(q[i]));
    }
}
 
// Evento F: fecha o caixa e redistribui os clientes, na ordem da fila.
static void close_checkout(Queue *q[], int open[], int c) {
    open[c] = 0;    // fechado antes de redistribuir, para não receber de volta
    printf("Caixa %d fechado\n", c);
    while (q_size(q[c]) > 0)
        arrive(q, open, q_dequeue(q[c]));
}
 
// Imprime a fila sem perder ninguém: tira cada cliente e o devolve no fim,
// q_size vezes, o que mantém a ordem original.
static void print_queue(Queue *q) {
    int n = q_size(q);
    for (int i = 0; i < n; i++) {
        int ticket = q_dequeue(q);
        printf(" %d", ticket);
        q_enqueue(q, ticket);
    }
}
 
int main(void) {
    FILE *f = fopen("events.txt", "rt");
    if (f == NULL) {
        fprintf(stderr, "Erro ao abrir events.txt.\n");
        return 1;
    }
    
    // 1 = aberto, 0 = fechado
    Queue *q[CHECKOUTS];
    int open[CHECKOUTS];
    for (int i = 0; i < CHECKOUTS; i++) {
        q[i] = q_create();
        open[i] = 1;
    }
 
    char event;
    while (fscanf(f, " %c", &event) == 1) {
        int n;
        if (event == 'C' && fscanf(f, "%d", &n) == 1)
            arrive(q, open, n);
        else if (event == 'A')
            serve(q, open);
        else if (event == 'F' && fscanf(f, "%d", &n) == 1)
            close_checkout(q, open, n);
    }
    fclose(f);
 
    printf("Situação final\n");
    for (int i = 0; i < CHECKOUTS; i++) {
        printf("Caixa %d:", i);
        if (!open[i])
            printf(" fechado");
        else if (q_size(q[i]) == 0)
            printf(" vazio");
        else
            print_queue(q[i]);
        printf("\n");
    }
 
    for (int i = 0; i < CHECKOUTS; i++)
        q_free(q[i]);
    return 0;
}