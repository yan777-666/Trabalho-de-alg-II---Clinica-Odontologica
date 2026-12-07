#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "entrada.h"
#include "pacientes.h"
#include "dentistas.h"
#include "consultas.h"
#include "relatorios.h"
#include "arquivos.h"

void menuPacientes(Paciente **pacientes, int *qtdPacientes, int *capPacientes,
                   const Consulta *consultas, int qtdConsultas) {
    int opcao;

    do {
        printf("\n========== MENU PACIENTES ==========\n");
        printf("1 - Cadastrar paciente\n");
        printf("2 - Consultar paciente\n");
        printf("3 - Alterar paciente\n");
        printf("4 - Remover paciente\n");
        printf("0 - Voltar\n");

        opcao = lerOpcao("Escolha: ");

        switch (opcao) {
            case 1:
                cadastrarPaciente(pacientes, qtdPacientes, capPacientes);
                break;
            case 2:
                consultarPaciente(*pacientes, *qtdPacientes);
                break;
            case 3:
                atualizarPaciente(*pacientes, *qtdPacientes);
                break;
            case 4:
                excluirPaciente(pacientes, qtdPacientes, capPacientes,
                                consultas, qtdConsultas);
                break;
            case 0:
                break;
            default:
                printf("\nOpcao invalida!\n");
        }
    } while (opcao != 0);
}

void menuDentistas(Dentista **dentistas, int *qtdDentistas, int *capDentistas,
                   const Consulta *consultas, int qtdConsultas) {
    int opcao;

    do {
        printf("\n========== MENU DENTISTAS ==========\n");
        printf("1 - Cadastrar dentista\n");
        printf("2 - Consultar dentista\n");
        printf("3 - Alterar dentista\n");
        printf("4 - Remover dentista\n");
        printf("0 - Voltar\n");

        opcao = lerOpcao("Escolha: ");

        switch (opcao) {
            case 1:
                cadastrarDentista(dentistas, qtdDentistas, capDentistas);
                break;
            case 2:
                consultarDentista(*dentistas, *qtdDentistas);
                break;
            case 3:
                alterarDentista(*dentistas, *qtdDentistas);
                break;
            case 4:
                removerDentista(dentistas, qtdDentistas, capDentistas,
                                consultas, qtdConsultas);
                break;
            case 0:
                break;
            default:
                printf("\nOpcao invalida!\n");
        }
    } while (opcao != 0);
}

void menuConsultas(Consulta **consultas, int *qtdConsultas, int *capConsultas,
                   const Paciente *pacientes, int qtdPacientes,
                   const Dentista *dentistas, int qtdDentistas) {
    int opcao;

    do {
        printf("\n========== MENU CONSULTAS ==========\n");
        printf("1 - Cadastrar consulta\n");
        printf("2 - Consultar consulta\n");
        printf("3 - Alterar consulta\n");
        printf("4 - Remover consulta\n");
        printf("5 - Listar todas as consultas\n");
        printf("0 - Voltar\n");

        opcao = lerOpcao("Escolha: ");

        switch (opcao) {
            case 1:
                cadastrarConsulta(consultas, qtdConsultas, capConsultas,
                                  pacientes, qtdPacientes, dentistas, qtdDentistas);
                break;
            case 2:
                consultarConsulta(*consultas, *qtdConsultas,
                                  pacientes, qtdPacientes, dentistas, qtdDentistas);
                break;
            case 3:
                atualizarConsulta(*consultas, *qtdConsultas,
                                  pacientes, qtdPacientes, dentistas, qtdDentistas);
                break;
            case 4:
                excluirConsulta(consultas, qtdConsultas, capConsultas);
                break;
            case 5:
                listarConsultas(*consultas, *qtdConsultas, *capConsultas,
                                pacientes, qtdPacientes, dentistas, qtdDentistas);
                break;
            case 0:
                break;
            default:
                printf("\nOpcao invalida!\n");
        }
    } while (opcao != 0);
}

int main(void) {
    Paciente *pacientes = NULL;
    Dentista *dentistas = NULL;
    Consulta *consultas = NULL;

    int qtdPacientes = 0, capPacientes = 0;
    int qtdDentistas = 0, capDentistas = 0;
    int qtdConsultas = 0, capConsultas = 0;

    int opcao;
    int salvou;

    if (!carregarPacientes(&pacientes, &qtdPacientes, &capPacientes) ||
        !carregarDentistas(&dentistas, &qtdDentistas, &capDentistas) ||
        !carregarConsultas(&consultas, &qtdConsultas, &capConsultas)) {
        printf("Erro ao alocar memoria para carregar os dados!\n");
        free(pacientes);
        free(dentistas);
        free(consultas);
        return 1;
    }

    printf("\n==========================================\n");
    printf("  SISTEMA DE GERENCIAMENTO ODONTOLOGICO\n");
    printf("==========================================\n");
    printf("Dados carregados: %d paciente(s), %d dentista(s), %d consulta(s).\n",
           qtdPacientes, qtdDentistas, qtdConsultas);

    do {
        printf("\n============== MENU PRINCIPAL ==============\n");
        printf("1 - Pacientes (cadastrar, consultar, alterar, remover)\n");
        printf("2 - Dentistas (cadastrar, consultar, alterar, remover)\n");
        printf("3 - Consultas (cadastrar, consultar, alterar, remover)\n");
        printf("4 - Listar todos os pacientes\n");
        printf("5 - Listar todos os dentistas\n");
        printf("6 - Mostrar consultas por caracteristica\n");
        printf("7 - Gerar relatorio de consultas (arquivo texto)\n");
        printf("0 - Sair\n");

        opcao = lerOpcao("Escolha: ");

        switch (opcao) {
            case 1:
                menuPacientes(&pacientes, &qtdPacientes, &capPacientes,
                              consultas, qtdConsultas);
                break;
            case 2:
                menuDentistas(&dentistas, &qtdDentistas, &capDentistas,
                              consultas, qtdConsultas);
                break;
            case 3:
                menuConsultas(&consultas, &qtdConsultas, &capConsultas,
                              pacientes, qtdPacientes, dentistas, qtdDentistas);
                break;
            case 4:
                listarPacientes(pacientes, qtdPacientes, capPacientes);
                break;
            case 5:
                listarDentistas(dentistas, qtdDentistas, capDentistas);
                break;
            case 6:
                consultasPorCaracteristica(consultas, qtdConsultas,
                                           pacientes, qtdPacientes,
                                           dentistas, qtdDentistas);
                break;
            case 7:
                gerarRelatorio(consultas, qtdConsultas,
                               pacientes, qtdPacientes,
                               dentistas, qtdDentistas);
                break;
            case 0:
                salvou = salvarPacientes(pacientes, qtdPacientes);
                salvou = salvarDentistas(dentistas, qtdDentistas) && salvou;
                salvou = salvarConsultas(consultas, qtdConsultas) && salvou;

                if (salvou) {
                    printf("\nDados salvos com sucesso!\n");
                } else {
                    printf("\nErro ao salvar os dados!\n");
                }
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
        }
    } while (opcao != 0);

    free(pacientes);
    free(dentistas);
    free(consultas);

    return 0;
}
