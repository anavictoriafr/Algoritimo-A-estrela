# Algoritmo A\* (A-Estrela) — Busca do Menor Caminho

## Sobre o projeto

Este projeto foi desenvolvido como parte da terceira avaliação da disciplina **Estrutura de Dados I (2026.2)**, da Universidade Federal da Paraíba (UFPB).

O objetivo é implementar o algoritmo *A (A-Estrela)*\* em linguagem C para encontrar o menor caminho entre duas posições em um mapa representado por uma grade com obstáculos.

O programa recebe as dimensões do mapa, sua representação, uma posição inicial e uma posição de destino. Em seguida, executa o algoritmo A\* e apresenta:

- O comprimento do menor caminho encontrado;
- O caminho desenhado no próprio mapa;
- A quantidade de posições exploradas pelo algoritmo.

## Sobre o algoritmo A\*

O A\* é um algoritmo de busca utilizado para encontrar caminhos de menor custo entre uma posição inicial e uma posição de destino.

Seu funcionamento combina dois valores:

- **g(n):** custo do caminho percorrido desde a posição inicial até a posição atual.
- **h(n):** estimativa do custo restante até o destino, chamada de heurística.

A partir desses valores, calcula:

**f(n) = g(n) + h(n)**

Neste projeto, é utilizada a **distância de Manhattan** como heurística, adequada para mapas em grade nos quais os movimentos são permitidos apenas nas quatro direções: cima, baixo, esquerda e direita.

Cada movimento possui custo igual a 1.

## Estrutura do projeto

O código está organizado utilizando o conceito de Tipo Abstrato de Dado (TAD), separando a interface da implementação.

```text
.
├── main.c
├── grafo.c
├── grafo.h
└── README.md
```

- **main.c:** responsável pela leitura da entrada, construção do mapa, criação do grafo e apresentação dos resultados.
- **grafo.h:** contém a interface do TAD Grafo, com as declarações das funções.
- **grafo.c:** contém a implementação das operações do grafo e do algoritmo A\*.

## Requisitos

- Compilador C (GCC).
- Terminal para compilação e execução.

## Compilação

Na pasta do projeto, execute:

```bash
gcc -Wall -Wextra -std=c11 main.c grafo.c -o caminho
```

## Execução

Após a compilação, execute:

```bash
./caminho
```

## Formato da entrada

A entrada deve seguir esta ordem:

1. Duas dimensões inteiras: número de linhas e número de colunas do mapa.
2. As linhas que representam o mapa.
3. As coordenadas da posição inicial.
4. As coordenadas da posição de destino.

### Representação do mapa

O mapa utiliza os seguintes caracteres:

| Caractere | Significado   |
| :-------: | ------------- |
|    `.`    | Posição livre |
|    `#`    | Obstáculo     |

As coordenadas são informadas no formato `linha coluna`, começando em zero.

Por exemplo, a primeira posição do mapa corresponde à coordenada `(0, 0)`.

### Exemplo de entrada

```text
5 5
...#.
##.#.
.....
.###.
.....
0 0
4 4
```

Nesse exemplo:

- O mapa possui 5 linhas e 5 colunas.
- A posição inicial é `(0, 0)`.
- A posição de destino é `(4, 4)`.
- As posições marcadas com `#` não podem ser atravessadas.

## Exemplo de resultado esperado

O menor caminho possui **8 movimentos**.

Uma representação possível do mapa após a execução é:

```text
S**#.
##*#.
..***
.###*
....G
```

Legenda:

| Caractere | Significado                               |
| :-------: | ----------------------------------------- |
|    `S`    | Posição inicial                           |
|    `G`    | Posição de destino                        |
|    `*`    | Posição pertencente ao caminho encontrado |
|    `.`    | Posição livre                             |
|    `#`    | Obstáculo                                 |

O programa também informa a quantidade de posições exploradas durante a execução do algoritmo.

A quantidade de posições exploradas depende da execução e dos critérios utilizados para selecionar posições com o mesmo custo estimado.

## Referências

- Red Blob Games. [Introduction to the A\* Algorithm](https://www.redblobgames.com/pathfinding/a-star/introduction.html).
- Russell e Norvig. *Inteligência Artificial: Uma Abordagem Moderna*.

## Informações acadêmicas

- **Nome:** Ana Victória Ferreira Ribeiro
- **Matrícula:** 20250044270
- **Disciplina:** Estrutura de Dados I
- **Professor:** Daniel Faustino Lacerda de Souza
- **Algoritmo escolhido:** A\* (A-Estrela)

## Vídeo de apresentação

