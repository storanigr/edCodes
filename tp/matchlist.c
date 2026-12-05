#include "matchlist.h"
#include <stdlib.h>

// node structure
typedef struct node Node;

struct node {
    Match *info;
    Node *next;
};

// matchlist structure (lista simplesmente encadeada com ponteiro para o último
struct matchlist {
    Node *first;
    Node *last;
    int n;
};

MatchList *ml_create(void) {
    MatchList *ml = (MatchList *) malloc(sizeof(MatchList));

    if (ml == NULL)
        return NULL;

    ml->first = NULL;
    ml->last = NULL;
    ml->n = 0;
    return ml;
}

int ml_append(MatchList *ml, Match *m) {
    if (ml == NULL || m == NULL)
        return 0;

    Node *new = (Node *) malloc(sizeof(Node));
    if (new == NULL)
        return 0;

    new->info = m;
    new->next = NULL;

    if (ml->first == NULL)
        ml->first = new;
    else
        ml->last->next = new;

    ml->last = new;
    ml->n++;
    return 1;
}

int ml_size(MatchList *ml) {
    if (ml == NULL)
        return 0;
    return ml->n;
}

Match *ml_get(MatchList *ml, int i) {
    if (ml == NULL || i < 0 || i >= ml->n)
        return NULL;

    Node *p = ml->first;
    for (int j = 0; j < i; j++)
        p = p->next;

    return p->info;
}

void ml_free(MatchList *ml) {
    if (ml == NULL)
        return;

    Node *p = ml->first;
    while (p != NULL) {
        Node *prox = p->next;
        match_free(p->info);
        free(p);
        p = prox;
    }
    free(ml);
}
