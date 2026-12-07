#ifndef PACIENTES_H
#define PACIENTES_H

#include "structs.h"

int buscarPaciente(const Paciente *pacientes, int quantidade, const char *cpf);
void imprimirPaciente(const Paciente *paciente);

void cadastrarPaciente(Paciente **pacientes, int *quantidade, int *capacidade);
void consultarPaciente(const Paciente *pacientes, int quantidade);
void atualizarPaciente(Paciente *pacientes, int quantidade);
void excluirPaciente(Paciente **pacientes, int *quantidade, int *capacidade,
                     const Consulta *consultas, int quantidadeConsultas);
void listarPacientes(const Paciente *pacientes, int quantidade, int capacidade);

#endif
