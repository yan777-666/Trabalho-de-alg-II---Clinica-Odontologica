#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "structs.h"

/* Carregam o arquivo binario para um vetor alocado dinamicamente
   (com FOLGA posicoes livres). Retornam 1 em sucesso e 0 se faltar memoria. */
int carregarPacientes(Paciente **pacientes, int *quantidade, int *capacidade);
int carregarDentistas(Dentista **dentistas, int *quantidade, int *capacidade);
int carregarConsultas(Consulta **consultas, int *quantidade, int *capacidade);

/* Retornam 1 em sucesso e 0 em caso de erro de gravacao. */
int salvarPacientes(const Paciente *pacientes, int quantidade);
int salvarDentistas(const Dentista *dentistas, int quantidade);
int salvarConsultas(const Consulta *consultas, int quantidade);

#endif
