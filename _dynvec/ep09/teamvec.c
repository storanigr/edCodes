#include "teamvec.h"
#include <stdlib.h>
#include <assert.h>

// TODO: defina aqui os campos de "struct teamvec" -- pense no que o TAD
// precisa guardar para saber quantos times tem e quanto espaço ainda sobra
struct teamvec {
    int n; //n° de times
    int n_max; //capacidade do vetor
    Team **vWteams; //vetor de times

};

TeamVec *tv_create(void) {
    TeamVec *tv = (TeamVec*)malloc(sizeof(TeamVec));
    if (tv == NULL)
        return NULL;

    tv->n = 0;
    tv->n_max = 4;
    //tv->vWteams = (Team *)malloc(tv->n_max * sizeof(Team)); erro
    tv->vWteams = (Team **)malloc(tv->n_max * sizeof(Team *));
    
    if(tv->vWteams == NULL){
        free(tv);
        return NULL;
    }
    
    return tv;
}

static int reallocate(TeamVec *tv){
    tv->n_max *= 2;
    tv->vWteams = (Team**)realloc(tv->vWteams, tv->n_max * sizeof(Team*));
    
    if(tv->vWteams == NULL){
        free(tv);
        return 0;
    }
    return 1;
}

void tv_insert(TeamVec *tv, Team *t) {
    if(tv->n == tv->n_max)
        reallocate(tv);
    tv->vWteams[tv->n++] = t;
   
}

int tv_size(TeamVec *tv) {
    return tv->n;
}

Team *tv_get(TeamVec *tv, int i) {
    // if (tv == NULL || i < 0 || i >= tv->n)
    //     return NULL;
    assert(i >= 0 && i < tv->n);
    return tv->vWteams[i];
}

void tv_free(TeamVec *tv) {
    int i = 0;
    while(i != tv->n){
        team_free(tv->vWteams[i]);
        i++;
    }   
    free(tv->vWteams);
    free(tv);
}