
/* Cada time tem um registro com id,
 nome, e cinco estatísticas (vitórias, empates, derrotas, gols marcados, gols sofridos)
  que começam zeradas — elas só serão atualizadas
   quando o campeonato processar resultados de partidas */

/* Saldo de Gols (S)
S = GM − GS 
— não é lido do arquivo, é calculado na hora de imprimir */
/* Pontos Ganhos (PG)
PG = 3V + E 
— também calculado, nunca armazenado no registro */

#include "team.h"
#include <stdlib.h>
#include <string.h>

// TODO: defina aqui os campos de "struct team"
struct team {
    int id;
    char *name;
    int *v; 
    // int wins;
    // int draws;
    // int losses;
    // int goals_scored;
    // int goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = (Team *)malloc(sizeof(Team));
    
    if (t == NULL)
        return NULL;

    t->id = id;

    t->name = (char *)malloc((strlen(name) + 1) * sizeof(char));
    if (t->name == NULL) {
        free(t);
        return NULL;
    }
    strcpy(t->name, name);

    t->v = (int *)calloc(5, sizeof(int));

    return t;

}

int team_id(Team *t) {
    return t->id;
}

const char *team_name(Team *t) {
    return t->name;
}

int team_wins(Team *t) {
    return t->v[0];
}

int team_draws(Team *t) {
    return t->v[1];
}

int team_losses(Team *t) {
    return t->v[2];
}

int team_goals_scored(Team *t) {
    return t->v[3];
}

int team_goals_conceded(Team *t) {
    return t->v[4];
}

void team_free(Team *t) {
    if (t == NULL)
        return;
    
    free(t->name);
    free(t->v);
    free(t);
}
