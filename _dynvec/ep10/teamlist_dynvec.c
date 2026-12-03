#include "teamlist.h"
#include <stdlib.h>

struct teamlist {
    int n;
    int n_max;
    Team **vWteams;
};

TeamList *tl_create(void) {
    TeamList *tl = (TeamList *) malloc(sizeof(TeamList));

    if (tl == NULL)
        return NULL;

    tl->n = 0;
    tl->n_max = 4;
    tl->vWteams = (Team **) malloc(tl->n_max * sizeof(Team *));

    if (tl->vWteams == NULL) {
        free(tl);
        return NULL;
    }

    return tl;
}

static int reallocate(TeamList *tl) {
    int newSz = tl->n_max * 2;
    Team **newV = (Team **) realloc(
        tl->vWteams, newSz * sizeof(Team *)
    );

    if (newV == NULL)
        return 0;

    tl->vWteams = newV;
    tl->n_max = newSz;
    return 1;
}

void tl_append(TeamList *tl, Team *t) {
    if (tl == NULL || t == NULL)
        return;

    if (tl->n == tl->n_max && !reallocate(tl))
        return;

    tl->vWteams[tl->n] = t;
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

    return tl->vWteams[i];
}

void tl_free(TeamList *tl) {
    if (tl == NULL)
        return;

    for (int i = 0; i < tl->n; i++)
        team_free(tl->vWteams[i]);

    free(tl->vWteams);
    free(tl);
}
