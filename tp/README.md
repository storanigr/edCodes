# Fechando o Campeonato

Trabalho de Programação (Estruturas de Dados, IFES Campus Serra).

## Integrante

- Nome: **IGOR ROCHA STORANI** — Matrícula: **20241BSI0238**

## Como executar

1. Mantenha `times.csv` e `partidas.csv` na pasta do projeto.
2. `make run` compila e executa.
3. `make clean` remove o executável e os objetos.

Para testar um cenário, copie-o para `partidas.csv`:

    cp partidas_vazio.csv partidas.csv      # não iniciado
    cp partidas_parcial.csv partidas.csv    # em andamento
    cp partidas_completo.csv partidas.csv   # encerrado

O programa imprime a tabela e o resumo e grava `classificacao.csv`.

## Estrutura do repositório

| Arquivo | Conteúdo |
|---|---|
| `main.c` | carga, apuração, classificação e relatório |
| `team.h` / `team.c` | TAD `Team` |
| `teamlist.h` / `teamlist.c` | TAD `TeamList` |
| `match.h` / `match.c` | TAD `Match` |
| `matchlist.h` / `matchlist.c` | TAD `MatchList` |
| `Makefile` | compilação e execução |
| `*.csv` | dados de entrada |

## Principais TADs

Todos são opacos: a estrutura fica no `.c` e o acesso é feito pelas funções do `.h`.

- **Team**: ID, nome e V, E, D, GM, GS.
- **TeamList**: lista duplamente encadeada de times.
- **Match**: ID da partida, IDs dos dois times e gols de cada um.
- **MatchList**: lista simplesmente encadeada, com ponteiro para o último.

## Decisões de implementação

- Saldo de gols e pontos são calculados quando consultados, nunca armazenados.
- A classificação usa inserção ordenada em uma segunda lista. Ela aponta para os mesmos times,
  por isso é liberada com `tl_free_nodes` e só a lista original libera os times (`tl_free`).
- A `MatchList` guarda `last` para preservar a ordem do arquivo,
  que desempata a maior goleada.
- O total de partidas é calculado como n(n-1)/2.
- Arquivo ausente ou linha inválida encerram o programa com mensagem, liberando a memória.
