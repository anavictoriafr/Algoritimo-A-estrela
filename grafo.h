
#ifndef GRAFO_H
#define GRAFO_H

/* Tipo opaco: o usuario da biblioteca so pode declarar Grafo *gr. */
typedef struct grafo Grafo;

/* --- criacao e destruicao ---------------------------------- */

/* Cria um grafo com nro_vert vertices, cada um com espaco para ate
   grau_max vizinhos. Se eh_ponderado for 1, aloca tambem a matriz
   de pesos. Devolve NULL se nro_vert <= 0, grau_max <= 0 ou se
   alguma alocacao falhar. Custo O(nro_vert). */
Grafo* cria_Grafo(int nro_vert, int grau_max, int eh_ponderado);

/* Libera as linhas de arestas (e de pesos), os vetores de
   ponteiros, o vetor grau e, por ultimo, a estrutura.
   Custo O(nro_vert). */
void libera_Grafo(Grafo* gr);

/* --- operacoes sobre arestas --------------------------------
   Devolvem 1 em caso de sucesso e 0 caso contrario. ---------- */

/* Insere a aresta (orig, dest) no fim da linha de orig. Se
   eh_digrafo for 0, insere tambem (dest, orig). Falha se gr for
   NULL, se algum vertice for invalido ou se a linha estiver cheia.
   O peso so e gravado se o grafo for ponderado. Custo O(1). */
int insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso);

/* Remove a aresta (orig, dest): procura dest na linha de orig e
   copia o ultimo vizinho para a posicao removida. Se eh_digrafo
   for 0, remove tambem (dest, orig). Falha se a aresta nao existir.
   Custo O(grau_max). */
int removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo);

/* --- consulta ----------------------------------------------- */

/* Mostra a lista de adjacencia, uma linha por vertice, com o grau
   e os vizinhos (e os pesos, se o grafo for ponderado). */
void imprime_Grafo(Grafo* gr);

//Declaracao funcao do algiritimo A-estrela

int a_estrela( Grafo* gr, int colunas, int inicio, int destino, int caminho[], int *tam_caminho, int *explorados);

#endif /* GRAFO_H */