#include "teamlist.h"
#include <stdlib.h>


typedef struct node Node;

struct node {
    Team *info;
    Node *next;
    Node *prev;
};


struct teamlist {
    Node *first;
    Node *last;
    int n;
};

TeamList *tl_create(void) {
    TeamList *tl = (TeamList *) malloc(sizeof(TeamList));

    if (tl == NULL)
        return NULL;

    tl->first = NULL;
    tl->last = NULL;
    tl->n = 0;

    return tl;
}

void tl_append(TeamList *tl, Team *t) {
    if (tl == NULL || t == NULL)
        return;

    Node *new = (Node *) malloc(sizeof(Node));
    if (new == NULL)
        return;

    new->info = t;
    new->next = NULL;
    new->prev = tl->last;

    if (tl->first == NULL)
        tl->first = new;
    else
        tl->last->next = new;

    tl->last = new;
    tl->n++;
}

int tl_size(TeamList *tl) {
    if (tl == NULL)
        return 0;
    return tl->n;
}

Team *tl_get(TeamList *tl, int i) {
    if (tl == NULL || i < 0 || i >= tl->n)
        return NULL;

    Node *p = tl->first;
    for (int j = 0; j < i; j++)
        p = p->next;

    return p->info;
}

void tl_free(TeamList *tl) {
    if (tl == NULL)
        return;

    Node *p = tl->first;
    while (p != NULL) {
        Node *proximo = p->next;
        team_free(p->info);
        free(p);
        p = proximo;
    }

    free(tl);
}
