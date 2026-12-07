#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "structs.h"

/* Item (f): mostra na tela as consultas a partir de uma caracteristica escolhida */
void consultasPorCaracteristica(const Consulta *consultas, int quantidade,
                                const Paciente *pacientes, int quantidadePacientes,
                                const Dentista *dentistas, int quantidadeDentistas);

/* Item (g): gera um relatorio de consultas em arquivo texto */
void gerarRelatorio(const Consulta *consultas, int quantidade,
                    const Paciente *pacientes, int quantidadePacientes,
                    const Dentista *dentistas, int quantidadeDentistas);

#endif
