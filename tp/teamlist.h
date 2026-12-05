#ifndef TEAMLIST_H
#define TEAMLIST_H

#include "team.h"

typedef struct teamlist TeamList;

TeamList *tl_create(void);
int tl_append(TeamList *tl, Team *t);
// Insere mantendo a ordem de classificação.
int tl_insert(TeamList *tl, Team *t);
Team *tl_find(TeamList *tl, int id);
int tl_size(TeamList *tl);
Team *tl_get(TeamList *tl, int i);
// Libera a lista e também os times.
void tl_free(TeamList *tl);
// Libera só os nós e a lista: para listas que não são donas dos times.
void tl_free_nodes(TeamList *tl);

#endif
