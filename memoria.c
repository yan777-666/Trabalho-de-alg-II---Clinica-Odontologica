#include <stdio.h>
#include <stdlib.h>
#include "memoria.h"

void *garantirEspaco(void *vetor, size_t tamElemento, int quantidade, int *capacidade) {
    void *novo;
    int novaCapacidade;

    if (quantidade < *capacidade) {
        return vetor;
    }

    novaCapacidade = quantidade + 1 + FOLGA;
    novo = realloc(vetor, (size_t)novaCapacidade * tamElemento);

    if (novo == NULL) {
        return NULL;
    }

    *capacidade = novaCapacidade;
    return novo;
}

void *liberarExcesso(void *vetor, size_t tamElemento, int quantidade, int *capacidade) {
    void *novo;
    int novaCapacidade;

    if (*capacidade - quantidade <= FOLGA) {
        return vetor;
    }

    novaCapacidade = quantidade + FOLGA;
    novo = realloc(vetor, (size_t)novaCapacidade * tamElemento);

    if (novo == NULL) {
        return vetor;
    }

    *capacidade = novaCapacidade;
    return novo;
}

void mostrarMemoria(const char *nome, int quantidade, int capacidade) {
    printf("\n[Memoria] %s: %d registro(s), capacidade %d, %d posicao(oes) livre(s).\n",
           nome, quantidade, capacidade, capacidade - quantidade);
}
