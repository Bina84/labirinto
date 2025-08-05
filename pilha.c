#include <stdlib.h>
#include "pilha.h"

Pilha* criarPilha() {
    Pilha* p = malloc(sizeof(Pilha));
    p->topo = NULL;
    return p;
}

void empilhar(Pilha* pilha, Posicao p) {
    No* novo = malloc(sizeof(No));
    novo->pos = p;
    novo->prox = pilha->topo;
    pilha->topo = novo;
}

Posicao desempilhar(Pilha* pilha) {
    Posicao invalida = {-1, -1};
    if (pilhaVazia(pilha)) return invalida;

    No* topo = pilha->topo;
    Posicao p = topo->pos;
    pilha->topo = topo->prox;
    free(topo);
    return p;
}

int pilhaVazia(Pilha* pilha) {
    return pilha->topo == NULL;
}

void liberarPilha(Pilha* pilha) {
    while (!pilhaVazia(pilha)) {
        desempilhar(pilha);
    }
    free(pilha);
}
