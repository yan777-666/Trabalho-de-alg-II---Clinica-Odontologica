#ifndef DENTISTAS_H
#define DENTISTAS_H

#include "structs.h"

int buscarDentistaCRO(const Dentista *dentistas, int quantidade, int cro);
void imprimirDentista(const Dentista *dentista);

void cadastrarDentista(Dentista **dentistas, int *quantidade, int *capacidade);
void consultarDentista(const Dentista *dentistas, int quantidade);
void alterarDentista(Dentista *dentistas, int quantidade);
void removerDentista(Dentista **dentistas, int *quantidade, int *capacidade,
                     const Consulta *consultas, int quantidadeConsultas);
void listarDentistas(const Dentista *dentistas, int quantidade, int capacidade);

#endif
