
#include "teamlist.h"
#include "matchlist.h"
#include <stdio.h>

static int utf8_continuation_bytes(const char *s) {
    int n = 0;
    for (const unsigned char *p = (const unsigned char *) s; *p; p++)
        if ((*p & 0xC0) == 0x80)
            n++;
    return n;
}

// Retorna 1 em caso de sucesso e 0 em caso de erro.
static int load_teams(const char *file, TeamList *tl) {
    FILE *f = fopen(file, "rt");
    if (f == NULL)
        return 0;

    // Lê e ignora tudo até a quebra de linha
    fscanf(f, "%*[^\n]\n");
    int id, r;
    char name[50];
    while ((r = fscanf(f, "%d,%49[^\r\n]", &id, name)) == 2) {
        if (tl_find(tl, id) != NULL)    // ID repetido
            break;
        Team *t = team_create(id, name);
        if (!tl_append(tl, t)) {
            team_free(t);
            break;
        }
    }
    fclose(f);
    return r == EOF;
}

// Retorna 1 em caso de sucesso e 0 em caso de erro.
static int load_matches(const char *file, TeamList *tl, MatchList *ml) {
    FILE *f = fopen(file, "rt");
    if (f == NULL)
        return 0;

    // Lê e ignora o cabeçalho
    fscanf(f, "%*[^\n]\n");
    int id, team1, team2, goals1, goals2, r;
    while ((r = fscanf(f, "%d,%d,%d,%d,%d",
                       &id, &team1, &team2, &goals1, &goals2)) == 5) {
        // recusa times inexistentes, time contra si mesmo e gols negativos
        if (tl_find(tl, team1) == NULL || tl_find(tl, team2) == NULL ||
            team1 == team2 || goals1 < 0 || goals2 < 0)
            break;
        Match *m = match_create(id, team1, team2, goals1, goals2);
        if (!ml_append(ml, m)) {
            match_free(m);
            break;
        }
    }
    fclose(f);
    return r == EOF;
}

// Cada partida conta para os dois times, com o placar invertido para o segundo.
static void compute_stats(TeamList *tl, MatchList *ml) {
    for (int i = 0; i < ml_size(ml); i++) {
        Match *m = ml_get(ml, i);
        team_match(tl_find(tl, match_team1(m)), match_goals1(m), match_goals2(m));
        team_match(tl_find(tl, match_team2(m)), match_goals2(m), match_goals1(m));
    }
}

// Nova lista, ordenada, apontando para os MESMOS times de tl.
// Por isso deve ser liberada com tl_free_nodes.
static TeamList *rank_teams(TeamList *tl) {
    TeamList *ranking = tl_create();
    if (ranking == NULL)
        return NULL;

    for (int i = 0; i < tl_size(tl); i++) {
        if (!tl_insert(ranking, tl_get(tl, i))) {
            tl_free_nodes(ranking);
            return NULL;
        }
    }
    return ranking;
}

static void print_table(TeamList *ranking) {
    printf("Pos ID  Time            V   E   D   GM  GS  S   PG\n");
    for (int i = 0; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);
        printf("%-3d %-3d %-15s", i + 1, team_id(t), team_name(t));
        // %-15s conta bytes: compensa os caracteres acentuados
        for (int j = 0; j < utf8_continuation_bytes(team_name(t)); j++)
            putchar(' ');
        printf(" %-3d %-3d %-3d %-3d %-3d %-3d %d\n",
               team_wins(t), team_draws(t), team_losses(t),
               team_goals_scored(t), team_goals_conceded(t),
               team_goal_diff(t), team_points(t));
    }
}

static void print_summary(TeamList *ranking, MatchList *ml) {
    int n = tl_size(ranking);
    int total = n * (n - 1) / 2;    // turno único: todos contra todos
    int played = ml_size(ml);

    printf("\n===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", played, total);
    if (played == 0) {
        printf("Nenhuma partida foi disputada ainda.\n");
        return;
    }

    Team *leader = tl_get(ranking, 0);
    printf("%s: %s (%d pontos)\n", played == total ? "Campeão" : "Líder",
           team_name(leader), team_points(leader));

    // Percorre na ordem da classificação e só troca se for melhor
    // no empate fica o time mais bem classificado.
    Team *attack = leader;
    Team *defense = leader;
    for (int i = 1; i < n; i++) {
        Team *t = tl_get(ranking, i);
        if (team_goals_scored(t) > team_goals_scored(attack))
            attack = t;
        if (team_goals_conceded(t) < team_goals_conceded(defense))
            defense = t;
    }
    printf("Melhor ataque: %s (%d gols marcados)\n",
           team_name(attack), team_goals_scored(attack));
    printf("Melhor defesa: %s (%d gols sofridos)\n",
           team_name(defense), team_goals_conceded(defense));

    // no empate fica a primeira partida do arquivo.
    Match *rout = ml_get(ml, 0);
    for (int i = 1; i < played; i++) {
        Match *m = ml_get(ml, i);
        if (match_goal_diff(m) > match_goal_diff(rout))
            rout = m;
    }
    printf("Maior goleada: %s %d x %d %s\n",
           team_name(tl_find(ranking, match_team1(rout))), match_goals1(rout),
           match_goals2(rout), team_name(tl_find(ranking, match_team2(rout))));
}

static int save_table(const char *file, TeamList *ranking) {
    FILE *f = fopen(file, "wt");
    if (f == NULL)
        return 0;

    fprintf(f, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");
    for (int i = 0; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);
        fprintf(f, "%d,%d,%s,%d,%d,%d,%d,%d,%d,%d\n",
                i + 1, team_id(t), team_name(t),
                team_wins(t), team_draws(t), team_losses(t),
                team_goals_scored(t), team_goals_conceded(t),
                team_goal_diff(t), team_points(t));
    }

    return fclose(f) == 0;
}

int main(void) {
    int status = 1;
    TeamList *tl = tl_create();
    MatchList *ml = ml_create();
    TeamList *ranking = NULL;

    if (tl == NULL || ml == NULL)
        fprintf(stderr, "Erro: memória insuficiente.\n");
    else if (!load_teams("times.csv", tl) || tl_size(tl) == 0)
        fprintf(stderr, "Erro ao ler times.csv.\n");
    else if (!load_matches("partidas.csv", tl, ml))
        fprintf(stderr, "Erro ao ler partidas.csv.\n");
    else {
        compute_stats(tl, ml);
        ranking = rank_teams(tl);
        if (ranking == NULL)
            fprintf(stderr, "Erro: memória insuficiente.\n");
        else {
            print_table(ranking);
            print_summary(ranking, ml);
            if (save_table("classificacao.csv", ranking))
                status = 0;
            else
                fprintf(stderr, "Erro ao gravar classificacao.csv.\n");
        }
    }

    tl_free_nodes(ranking);    
    tl_free(tl);              
    ml_free(ml);
    return status;
}
