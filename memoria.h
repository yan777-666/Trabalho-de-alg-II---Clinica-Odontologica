#ifndef MEMORIA_H
#define MEMORIA_H

#include <stddef.h>

/* Quantidade de posicoes livres mantidas em cada vetor (facil de alterar) */
#define FOLGA 5

/* Se o vetor estiver cheio, realoca para (quantidade + 1 + FOLGA) posicoes.
   Retorna o ponteiro (novo ou o mesmo) ou NULL se a realocacao falhar. */
void *garantirEspaco(void *vetor, size_t tamElemento, int quantidade, int *capacidade);

/* Se houver mais de FOLGA posicoes livres, realoca para (quantidade + FOLGA).
   Retorna sempre um ponteiro valido para o vetor. */
void *liberarExcesso(void *vetor, size_t tamElemento, int quantidade, int *capacidade);

void mostrarMemoria(const char *nome, int quantidade, int capacidade);

#endif
