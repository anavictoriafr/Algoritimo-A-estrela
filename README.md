# Algoritmo A\* (A-Estrela) — Busca do Menor Caminho

## Sobre o projeto

Este projeto foi desenvolvido como parte da terceira avaliação da disciplina **Estrutura de Dados I (2026.2)**, da Universidade Federal da Paraíba (UFPB).

O objetivo é implementar o algoritmo **A\* (A-Estrela)** em linguagem C para encontrar o menor caminho entre duas posições em um mapa representado por uma grade com obstáculos.

O programa recebe as dimensões do mapa, sua representação, uma posição inicial e uma posição de destino. Em seguida, executa o algoritmo A\* e apresenta:

- O comprimento do menor caminho encontrado;
- O caminho desenhado no próprio mapa;
- A quantidade de posições exploradas pelo algoritmo.

## Sobre o algoritmo A\*

O A\* é um algoritmo de busca utilizado para encontrar caminhos de menor custo entre uma posição inicial e uma posição de destino.

Ele calcula o menor caminho com base em:

- **g(n):** custo do caminho percorrido desde a posição inicial até a posição atual.
- **h(n):** estimativa do custo restante até o destino, chamada de heurística.

A partir desses valores, calcula:

**f(n) = g(n) + h(n)**

Neste projeto, é utilizada a **distância de Manhattan** como heurística, uma vez que ela é adequada para mapas em grade nos quais os movimentos são permitidos apenas nas quatro direções: cima, baixo, esquerda e direita.

Cada movimento possui custo igual a 1.

## Estrutura do projeto

O código está organizado utilizando o conceito de Tipo Abstrato de Dado (TAD), separando a interface da implementação.

```text
.
├── main.c
├── grafo.c
├── grafo.h
├── LICENSE
└── README.md
```

- **main.c:** responsável pela leitura da entrada, construção do mapa, criação do grafo e apresentação dos resultados.
- **grafo.h:** contém a interface do TAD Grafo, com as declarações das funções.
- **grafo.c:** contém a implementação das operações do grafo e do algoritmo A\*.
- **LICENSE:** licença do repositório.

## Créditos

- `grafo.c` e `grafo.h` (TAD Grafo com lista de adjacência: `cria_Grafo`,
  `libera_Grafo`, `insereAresta`, `removeAresta`, `imprime_Grafo`) foram
  reaproveitados da biblioteca de grafos da disciplina, implementada pelo
  professor Daniel Faustino Lacerda de Souza (repositório `exemplosed1`).
- A função `a_estrela` (acrescentada a `grafo.c` e declarada em `grafo.h`)
  e o `main.c` foram implementados por mim.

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

**Limite:** o mapa pode ter no máximo **10.000 células** (por exemplo, 100×100). 

### Erros tratados

O programa realiza verificações para garantir que os dados de entrada sejam válidos antes de executar o algoritmo. Caso alguma inconsistência seja identificada, uma mensagem de erro é exibida e a execução é encerrada.

São tratados os seguintes casos:

- **Dimensões inválidas:** quando o número de linhas ou colunas é inválido ou ultrapassa o limite máximo permitido.
- **Caracteres inválidos no mapa:** quando são encontrados símbolos diferentes de `.` (posição livre) e `#` (obstáculo).
- **Coordenadas inválidas:** quando as posições de início ou destino estão fora dos limites do mapa.
- **Posições bloqueadas:** quando o ponto de início ou o destino está localizado sobre um obstáculo (`#`).
- **Ausência de caminho:** quando não existe uma rota possível entre o início e o destino. Nesse caso, o programa informa: `"Nao existe caminho ate o destino."`.

## Exemplo 1: caminho encontrado 

Entrada: 

```
5 5
...#.
##.#.
.....
.###.
.....
0 0
4 4
``` 
Saida:

 ``` 
Menor caminho: 8 movimentos
Posicoes exploradas: 9
Mapa com o caminho:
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

## Exemplo 2: sem caminho 

Entrada: 

```
3 3
.#.
.#.
.#.
0 0
0 2
``` 

Saída esperada: 

```
Nao existe caminho ate o destino.
Posicoes exploradas: 3
``` 

## Complexidade e limites 

A cada iteração, o algoritmo procura o vértice aberto com menor `f(n)` **varrendo todos os V vértices** (V = linhas × colunas), e o laço principal pode executar até V vezes. Por isso: 

- **Tempo:** O(V²) no pior caso.
- **Memória:** O(V) (vetores `g_score`, `came_from`, `aberto`, `fechado`, mais o grafo e o mapa).

Onde V representa o número total de vértices do grafo, equivalente ao número de células do mapa.


## Referências

- Red Blob Games. [Introduction to the A\* Algorithm](https://www.redblobgames.com/pathfinding/a-star/introduction.html).

## Informações acadêmicas

- **Nome:** Ana Victória Ferreira Ribeiro
- **Matrícula:** 20250044270
- **Disciplina:** Estrutura de Dados I
- **Professor:** Daniel Faustino Lacerda de Souza
- **Algoritmo escolhido:** A\* (A-Estrela)

## Vídeo de apresentação
https://youtu.be/f50fIy5n308
