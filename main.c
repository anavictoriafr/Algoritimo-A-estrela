#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"


int main() {

    int linhas, colunas;

    int inicio_l, inicio_c;
    int destino_l, destino_c;

    // Leitura das dimensoes
    printf("Quantidade de linhas e colunas: ");
    if (scanf("%d %d", &linhas, &colunas) != 2 ||
        linhas <= 0 || colunas <= 0 ||
        (long long)linhas * colunas > 10000){

        printf("Dimensoes invalidas, máximo de 10000 posicoes.\n");
        return 1;
    }

    int n = linhas * colunas;

    // Alocacao do mapa
    char **mapa = malloc(linhas * sizeof(char*));

    if (mapa == NULL)
        return 1;

    for (int i = 0; i < linhas; i++) {

        mapa[i] = malloc((colunas + 1) * sizeof(char));

        if (mapa[i] == NULL) {
            for (int j = 0; j < i; j++)
                free(mapa[j]);

            free(mapa);
            return 1;
        }
    }

    // Leitura do mapa
    printf("Digite o mapa ('.' livre e '#' obstaculo):\n");

    for (int i = 0; i < linhas; i++) {
       for (int j = 0; j < colunas; j++) {

        // o espaco antes do %c ignora quebras de linha e espacos
            if (scanf(" %c", &mapa[i][j]) != 1 ||
                (mapa[i][j] != '.' && mapa[i][j] != '#')) {

                printf("Mapa invalido.\n");

                for (int k = 0; k < linhas; k++)
                free(mapa[k]);

                free(mapa);
                return 1;
            }
        }
        mapa[i][colunas] = '\0';   // fecha a string da linha
    }

    // Leitura das coordenadas
    printf("Posicao inicial (linha coluna): ");
    if (scanf("%d %d", &inicio_l, &inicio_c) != 2) {
        printf("Coordenadas invalidas.\n");
        goto erro_mapa;
    }

    printf("Posicao final (linha coluna): ");
    if (scanf("%d %d", &destino_l, &destino_c) != 2) {
        printf("Coordenadas invalidas.\n");
        goto erro_mapa;
    }

    // Verifica os limites do mapa
    if (inicio_l < 0 || inicio_l >= linhas ||
        inicio_c < 0 || inicio_c >= colunas ||
        destino_l < 0 || destino_l >= linhas ||
        destino_c < 0 || destino_c >= colunas) {

        printf("Coordenadas fora do mapa.\n");
        goto erro_mapa;
    }

    // Verifica se inicio e destino estao livres
    if (mapa[inicio_l][inicio_c] == '#' ||
        mapa[destino_l][destino_c] == '#') {

        printf("Inicio ou destino esta em um obstaculo.\n");
        goto erro_mapa;
    }

    // Converte as coordenadas em vertices
    int inicio = inicio_l * colunas + inicio_c;

    int destino = destino_l * colunas + destino_c;

    // Cria o grafo: 4 vizinhos por vertice, sem pesos
    Grafo *gr = cria_Grafo(n, 4, 0);

    if (gr == NULL) {
        printf("Erro ao criar grafo.\n");
        goto erro_mapa;
    }

    // Constroi as arestas do grafo
    for (int l = 0; l < linhas; l++) {

        for (int c = 0; c < colunas; c++) {

            // Ignora obstaculos
            if (mapa[l][c] == '#')
                continue;

            int atual = l * colunas + c;

            // Vizinho da direita
            if (c + 1 < colunas && mapa[l][c + 1] != '#') {

                int direita = atual + 1;

                if (!insereAresta(gr, atual, direita, 0, 1.0)) {
                    printf("Erro ao inserir aresta.\n");
                    libera_Grafo(gr);
                    goto erro_mapa;
                }
            }

            // Vizinho de baixo
            if (l + 1 < linhas && mapa[l + 1][c] != '#') {

                int baixo = atual + colunas;

                if (!insereAresta(gr, atual, baixo, 0, 1.0)) {
                    printf("Erro ao inserir aresta.\n");
                    libera_Grafo(gr);
                    goto erro_mapa;
                }
            }
        }
    }

    // Aloca o vetor para guardar o caminho
    int *caminho = malloc(n * sizeof(int));

    if (caminho == NULL) {
        libera_Grafo(gr);
        goto erro_mapa;
    }

    int tamanho;
    int explorados;

    // Executa o A*
    int resultado = a_estrela(  gr, linhas, colunas, inicio, destino, caminho, &tamanho, &explorados);

    if (resultado == 1) {

        // Desenha o caminho no mapa
        for (int i = 0; i < tamanho; i++) {

            int l = caminho[i] / colunas;
            int c = caminho[i] % colunas;

            if (caminho[i] != inicio &&
                caminho[i] != destino) {

                mapa[l][c] = '*';
            }
        }

        mapa[inicio_l][inicio_c] = 'S';
        mapa[destino_l][destino_c] = 'G';

        printf("\nMenor caminho: %d movimentos\n", tamanho - 1);

        printf("Posicoes exploradas: %d\n", explorados);

        printf("\nMapa com o caminho:\n");

        for (int i = 0; i < linhas; i++)
            printf("%s\n", mapa[i]);

    } else if (resultado == 0) {

        printf("\nNao existe caminho ate o destino.\n");
        printf("Posicoes exploradas: %d\n", explorados);

    } else {

        printf("Erro na execucao do A*.\n");
    }

    free(caminho);
    libera_Grafo(gr);

erro_mapa:

    for (int i = 0; i < linhas; i++)
        free(mapa[i]);

    free(mapa);

    return 0;
}