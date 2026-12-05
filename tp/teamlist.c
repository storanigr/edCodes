#include "teamlist.h"
#include <stdlib.h>

// node structure
typedef struct node Node;

struct node {
    Team *info;
    Node *next;
    Node *prev;
};

// teamlist structure (lista duplamente encadeada)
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

int tl_append(TeamList *tl, Team *t) {
    if (tl == NULL || t == NULL)
        return 0;

    Node *new = (Node *)malloc(sizeof(Node));
    if (new == NULL)
        return 0;

    new->info = t;
    new->next = NULL;
    new->prev = tl->last;

    if (tl->first == NULL)
        tl->first = new;
    else
        tl->last->next = new;

    tl->last = new;
    tl->n++;
    return 1;
}

static int ranks_before(Team *a, Team *b) {
    if (team_points(a) != team_points(b))
        return team_points(a) > team_points(b);
    if (team_wins(a) != team_wins(b))
        return team_wins(a) > team_wins(b);
    if (team_goal_diff(a) != team_goal_diff(b))
        return team_goal_diff(a) > team_goal_diff(b);
    if (team_goals_scored(a) != team_goals_scored(b))
        return team_goals_scored(a) > team_goals_scored(b);
    return team_id(a) < team_id(b);
}

int tl_insert(TeamList *tl, Team *t) {
    if (tl == NULL || t == NULL)
        return 0;

    Node *new = (Node *)malloc(sizeof(Node));
    if (new == NULL)
        return 0;
    new->info = t;

    // p para no primeiro time que deve ficar depois de t (NULL = fim da lista)
    Node *p = tl->first;
    while (p != NULL && !ranks_before(t, p->info))
        p = p->next;

    new->next = p;
    new->prev = (p == NULL) ? tl->last : p->prev;

    if (new->prev == NULL)
        tl->first = new;
    else
        new->prev->next = new;

    if (p == NULL)
        tl->last = new;
    else
        p->prev = new;

    tl->n++;
    return 1;
}

Team *tl_find(TeamList *tl, int id) {
    if (tl == NULL)
        return NULL;

    for (Node *p = tl->first; p != NULL; p = p->next)
        if (team_id(p->info) == id)
            return p->info;

    return NULL;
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

void tl_free_nodes(TeamList *tl) {
    if (tl == NULL)
        return;

    Node *p = tl->first;
    while (p != NULL) {
        Node *prox = p->next;
        free(p);
        p = prox;
    }

    free(tl);
}

void tl_free(TeamList *tl) {
    if (tl == NULL)
        return;

    for (Node *p = tl->first; p != NULL; p = p->next)
        team_free(p->info);

    tl_free_nodes(tl);
}
