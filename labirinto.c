#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

#define MAX_LINHAS 100
#define MAX_COLUNAS 100

char labirinto[MAX_LINHAS][MAX_COLUNAS];
int visitado[MAX_LINHAS][MAX_COLUNAS];
int linhas = 0, colunas = 0;

// Função para ler o labirinto do arquivo
void lerLabirinto(const char* nomeArquivo) {
    FILE* f = fopen(nomeArquivo, "r");
    if (!f) {
        perror("Erro ao abrir o arquivo");
        exit(1);
    }

    char linha[102];
    while (fgets(linha, sizeof(linha), f)) {
        for (colunas = 0; linha[colunas] != '\0' && linha[colunas] != '\n'; colunas++) {
            labirinto[linhas][colunas] = linha[colunas];
            visitado[linhas][colunas] = 0;
        }
        linhas++;
    }

    fclose(f);
}

// Verifica se a posição é válida e ainda não visitada
int posicaoValida(int l, int c) {
    return l >= 0 && l < linhas &&
           c >= 0 && c < colunas &&
           labirinto[l][c] != '#' &&
           !visitado[l][c];
}

void mostrarLabirinto() {
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            printf("%c", labirinto[i][j]);
        }
        printf("\n");
    }
}
int main() {
    lerLabirinto("labirinto.txt");

    Posicao inicio, atual;
    int acheiInicio = 0;

    // Procurar o ponto inicial 'S'
    for (int i = 0; i < linhas && !acheiInicio; i++) {
        for (int j = 0; j < colunas && !acheiInicio; j++) {
            if (labirinto[i][j] == 'S') {
                inicio.linha = i;
                inicio.coluna = j;
                acheiInicio = 1;
            }
        }
    }

    if (!acheiInicio) {
        printf("Ponto inicial 'S' não encontrado!\n");
        return 1;
    }

    Pilha* caminho = criarPilha();
    empilhar(caminho, inicio);
    visitado[inicio.linha][inicio.coluna] = 1;

    int encontrou = 0;

    while (!pilhaVazia(caminho)) {
        atual = desempilhar(caminho);

        if (labirinto[atual.linha][atual.coluna] == 'T') {
            encontrou = 1;
            break;
        }

        // Marcar o caminho com '.'
        if (labirinto[atual.linha][atual.coluna] == ' ')
            labirinto[atual.linha][atual.coluna] = '.';

        // Tentativas: cima, baixo, esquerda, direita
        Posicao vizinhos[4] = {
            {atual.linha - 1, atual.coluna},
            {atual.linha + 1, atual.coluna},
            {atual.linha, atual.coluna - 1},
            {atual.linha, atual.coluna + 1}
        };

        for (int i = 0; i < 4; i++) {
            int l = vizinhos[i].linha;
            int c = vizinhos[i].coluna;

            if (posicaoValida(l, c)) {
                empilhar(caminho, vizinhos[i]);
                visitado[l][c] = 1;
            }
        }
    }

    if (encontrou) {
        printf("Tesouro encontrado!\n");
    } else {
        printf("Tesouro não encontrado.\n");
    }

    mostrarLabirinto();
    liberarPilha(caminho);
    return 0;
}

