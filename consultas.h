#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "structs.h"

int buscarConsulta(const Consulta *consultas, int quantidade, int idConsulta);

void imprimirConsulta(const Consulta *consulta,
                      const Paciente *pacientes, int quantidadePacientes,
                      const Dentista *dentistas, int quantidadeDentistas);

void cadastrarConsulta(Consulta **consultas, int *quantidade, int *capacidade,
                       const Paciente *pacientes, int quantidadePacientes,
                       const Dentista *dentistas, int quantidadeDentistas);

void consultarConsulta(const Consulta *consultas, int quantidade,
                       const Paciente *pacientes, int quantidadePacientes,
                       const Dentista *dentistas, int quantidadeDentistas);

void atualizarConsulta(Consulta *consultas, int quantidade,
                       const Paciente *pacientes, int quantidadePacientes,
                       const Dentista *dentistas, int quantidadeDentistas);

void excluirConsulta(Consulta **consultas, int *quantidade, int *capacidade);

void listarConsultas(const Consulta *consultas, int quantidade, int capacidade,
                     const Paciente *pacientes, int quantidadePacientes,
                     const Dentista *dentistas, int quantidadeDentistas);

#endif
