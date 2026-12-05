#ifndef MATCHLIST_H
#define MATCHLIST_H

#include "match.h"

typedef struct matchlist MatchList;

MatchList *ml_create(void);
// Retorna 1 se inseriu e 0 em caso de erro (a partida continua com quem chamou).
int ml_append(MatchList *ml, Match *m);
int ml_size(MatchList *ml);
Match *ml_get(MatchList *ml, int i);
// Libera a lista e também as partidas.
void ml_free(MatchList *ml);

#endif
