#ifndef PILHA_H
#define PILHA_H

typedef struct {
    int linha;
    int coluna;
} Posicao;

typedef struct No {
    Posicao pos;
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

Pilha* criarPilha();
void empilhar(Pilha* pilha, Posicao p);
Posicao desempilhar(Pilha* pilha);
int pilhaVazia(Pilha* pilha);
void liberarPilha(Pilha* pilha);

#endif
