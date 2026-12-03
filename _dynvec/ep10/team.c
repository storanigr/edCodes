#include "team.h"
#include <stdlib.h>
#include <string.h>

struct team {
    int id;
    char *name;
    int *v;
};

Team *team_create(int id, const char *name) {
    Team *t = (Team *) malloc(sizeof(Team));

    if (t == NULL)
        return NULL;

    t->name = (char *) malloc((strlen(name) + 1) * sizeof(char));
    if (t->name == NULL) {
        free(t);
        return NULL;
    }

    strcpy(t->name, name);
    t->id = id;

    t->v = (int *) calloc(5, sizeof(int));
    if (t->v == NULL) {
        free(t->name);
        free(t);
        return NULL;
    }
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
