#ifndef MATCH_H
#define MATCH_H

// Tipo opaco: uma partida, com os mesmos campos do arquivo partidas.csv.
typedef struct match Match;

// team1 e team2 são os IDs dos times. Retorna NULL se faltar memória.
Match *match_create(int id, int team1, int team2, int goals1, int goals2);

int match_id(Match *m);
int match_team1(Match *m);
int match_team2(Match *m);
int match_goals1(Match *m);
int match_goals2(Match *m);

// Diferença de gols, sempre não negativa.
int match_goal_diff(Match *m);
void match_free(Match *m);

#endif
