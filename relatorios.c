#include <stdio.h>
#include <string.h>
#include "relatorios.h"
#include "consultas.h"
#include "pacientes.h"
#include "dentistas.h"
#include "entrada.h"

#define FILTRO_DATA_EXATA 1
#define FILTRO_CPF 2
#define FILTRO_CRO 3
#define FILTRO_PERIODO 4
#define FILTRO_PROCEDIMENTO 5

typedef struct {
    int tipo;
    int numero;
    char texto[TAM_NOME];
    int dataInicio;
    int dataFim;
} Filtro;

static int consultaCombina(const Consulta *consulta, const Filtro *filtro) {
    int data;

    switch (filtro->tipo) {
        case FILTRO_DATA_EXATA:
            return strcmp(consulta->dataConsulta, filtro->texto) == 0;

        case FILTRO_CPF:
            return strcmp(consulta->cpfPaciente, filtro->texto) == 0;

        case FILTRO_CRO:
            return consulta->croDentista == filtro->numero;

        case FILTRO_PERIODO:
            data = dataParaNumero(consulta->dataConsulta);
            return data >= filtro->dataInicio && data <= filtro->dataFim;

        case FILTRO_PROCEDIMENTO:
            return contemTexto(consulta->procedimento, filtro->texto);
    }

    return 0;
}

/* Pergunta o valor do filtro ao usuario e monta a descricao dele */
static int lerFiltro(int tipo, Filtro *filtro, char *descricao, int tamDescricao) {
    char data[TAM_DATA];
    char hoje[TAM_DATA];

    memset(filtro, 0, sizeof(Filtro));
    filtro->tipo = tipo;

    switch (tipo) {
        case FILTRO_DATA_EXATA:
            if (!lerData("Data da consulta (DD/MM/AAAA): ", filtro->texto)) {
                printf("\nData invalida!\n");
                return 0;
            }
            snprintf(descricao, tamDescricao, "Consultas realizadas em %s", filtro->texto);
            break;

        case FILTRO_CPF:
            if (!lerCPF("CPF do paciente: ", filtro->texto)) {
                printf("\nCPF invalido!\n");
                return 0;
            }
            snprintf(descricao, tamDescricao, "Consultas do paciente de CPF %s", filtro->texto);
            break;

        case FILTRO_CRO:
            if (!lerInteiro("CRO do dentista: ", &filtro->numero)) {
                printf("\nCRO invalido!\n");
                return 0;
            }
            snprintf(descricao, tamDescricao, "Consultas do dentista de CRO %d", filtro->numero);
            break;

        case FILTRO_PERIODO:
            if (!lerData("Data inicial (DD/MM/AAAA): ", data)) {
                printf("\nData invalida!\n");
                return 0;
            }
            dataAtual(hoje);
            filtro->dataInicio = dataParaNumero(data);
            filtro->dataFim = dataParaNumero(hoje);
            if (filtro->dataInicio > filtro->dataFim) {
                printf("\nA data informada e posterior a data de hoje (%s)!\n", hoje);
                return 0;
            }
            snprintf(descricao, tamDescricao, "Consultas de %s ate hoje (%s)", data, hoje);
            break;

        case FILTRO_PROCEDIMENTO:
            if (!lerTexto("Procedimento (ou parte do nome): ", filtro->texto, TAM_PROCEDIMENTO)) {
                printf("\nProcedimento invalido!\n");
                return 0;
            }
            snprintf(descricao, tamDescricao, "Consultas com procedimento contendo \"%s\"",
                     filtro->texto);
            break;

        default:
            return 0;
    }

    return 1;
}

void consultasPorCaracteristica(const Consulta *consultas, int quantidade,
                                const Paciente *pacientes, int quantidadePacientes,
                                const Dentista *dentistas, int quantidadeDentistas) {
    Filtro filtro;
    char descricao[200];
    int opcao;
    int tipo;
    int i;
    int encontradas = 0;

    if (quantidade == 0) {
        printf("\nNenhuma consulta cadastrada!\n");
        return;
    }

    printf("\n--- CONSULTAS POR CARACTERISTICA ---\n");
    printf("1 - Por data da consulta\n");
    printf("2 - Por paciente (CPF)\n");
    printf("3 - Por dentista (CRO)\n");
    opcao = lerOpcao("Escolha: ");

    if (opcao == 1) {
        tipo = FILTRO_DATA_EXATA;
    } else if (opcao == 2) {
        tipo = FILTRO_CPF;
    } else if (opcao == 3) {
        tipo = FILTRO_CRO;
    } else {
        printf("\nOpcao invalida!\n");
        return;
    }

    if (!lerFiltro(tipo, &filtro, descricao, 200)) {
        return;
    }

    printf("\n%s\n", descricao);

    for (i = 0; i < quantidade; i++) {
        if (consultaCombina(&consultas[i], &filtro)) {
            encontradas++;
            printf("\n--- Resultado %d ---\n", encontradas);
            imprimirConsulta(&consultas[i], pacientes, quantidadePacientes,
                             dentistas, quantidadeDentistas);
        }
    }

    if (encontradas == 0) {
        printf("\nNenhuma consulta encontrada!\n");
    } else {
        printf("\nTotal de consultas encontradas: %d\n", encontradas);
    }
}

static void escreverConsulta(FILE *arquivo, int numero, const Consulta *consulta,
                             const Paciente *pacientes, int quantidadePacientes,
                             const Dentista *dentistas, int quantidadeDentistas) {
    int iPaciente = buscarPaciente(pacientes, quantidadePacientes, consulta->cpfPaciente);
    int iDentista = buscarDentistaCRO(dentistas, quantidadeDentistas, consulta->croDentista);

    fprintf(arquivo, "CONSULTA %d (ID %d)\n", numero, consulta->idConsulta);
    fprintf(arquivo, "  Data: %s    Horario: %s\n", consulta->dataConsulta, consulta->horario);
    fprintf(arquivo, "  Procedimento: %s\n", consulta->procedimento);
    fprintf(arquivo, "  Valor cobrado: R$ %.2f\n", consulta->valor);

    fprintf(arquivo, "  PACIENTE\n");
    if (iPaciente != -1) {
        fprintf(arquivo, "    CPF: %s\n", pacientes[iPaciente].cpf);
        fprintf(arquivo, "    Nome: %s\n", pacientes[iPaciente].nome);
        fprintf(arquivo, "    Data de nascimento: %s\n", pacientes[iPaciente].dataNascimento);
        fprintf(arquivo, "    Telefone: %s\n", pacientes[iPaciente].telefone);
        fprintf(arquivo, "    Convenio: %s\n", pacientes[iPaciente].convenio ? "Sim" : "Nao");
    } else {
        fprintf(arquivo, "    (paciente nao encontrado, CPF %s)\n", consulta->cpfPaciente);
    }

    fprintf(arquivo, "  DENTISTA\n");
    if (iDentista != -1) {
        fprintf(arquivo, "    CRO: %d\n", dentistas[iDentista].cro);
        fprintf(arquivo, "    Nome: %s\n", dentistas[iDentista].nome);
        fprintf(arquivo, "    Especialidade: %s\n", dentistas[iDentista].especialidade);
        fprintf(arquivo, "    Telefone: %s\n", dentistas[iDentista].telefone);
        fprintf(arquivo, "    Valor base da consulta: R$ %.2f\n", dentistas[iDentista].valorConsulta);
    } else {
        fprintf(arquivo, "    (dentista nao encontrado, CRO %d)\n", consulta->croDentista);
    }

    fprintf(arquivo, "----------------------------------------------------------------\n");
}

void gerarRelatorio(const Consulta *consultas, int quantidade,
                    const Paciente *pacientes, int quantidadePacientes,
                    const Dentista *dentistas, int quantidadeDentistas) {
    Filtro filtro;
    FILE *arquivo;
    char descricao[200];
    char hoje[TAM_DATA];
    const char *nomeArquivo;
    int opcao;
    int tipo;
    int i;
    int encontradas = 0;
    float total = 0;

    if (quantidade == 0) {
        printf("\nNenhuma consulta cadastrada!\n");
        return;
    }

    printf("\n--- GERAR RELATORIO DE CONSULTAS ---\n");
    printf("1 - Consultas a partir de uma data ate hoje (relatorio_periodo.txt)\n");
    printf("2 - Consultas de um dentista (relatorio_dentista.txt)\n");
    printf("3 - Consultas de um procedimento (relatorio_procedimento.txt)\n");
    opcao = lerOpcao("Escolha: ");

    if (opcao == 1) {
        tipo = FILTRO_PERIODO;
        nomeArquivo = "relatorio_periodo.txt";
    } else if (opcao == 2) {
        tipo = FILTRO_CRO;
        nomeArquivo = "relatorio_dentista.txt";
    } else if (opcao == 3) {
        tipo = FILTRO_PROCEDIMENTO;
        nomeArquivo = "relatorio_procedimento.txt";
    } else {
        printf("\nOpcao invalida!\n");
        return;
    }

    if (!lerFiltro(tipo, &filtro, descricao, 200)) {
        return;
    }

    for (i = 0; i < quantidade; i++) {
        if (consultaCombina(&consultas[i], &filtro)) {
            encontradas++;
        }
    }

    if (encontradas == 0) {
        printf("\nNenhuma consulta encontrada. O relatorio nao foi gerado.\n");
        return;
    }

    arquivo = fopen(nomeArquivo, "w");

    if (arquivo == NULL) {
        printf("\nErro ao criar o arquivo %s!\n", nomeArquivo);
        return;
    }

    dataAtual(hoje);

    fprintf(arquivo, "================================================================\n");
    fprintf(arquivo, "         CLINICA ODONTOLOGICA - RELATORIO DE CONSULTAS\n");
    fprintf(arquivo, "================================================================\n");
    fprintf(arquivo, "Gerado em: %s\n", hoje);
    fprintf(arquivo, "Filtro: %s\n", descricao);
    fprintf(arquivo, "Total de consultas: %d\n", encontradas);
    fprintf(arquivo, "================================================================\n\n");

    encontradas = 0;

    for (i = 0; i < quantidade; i++) {
        if (consultaCombina(&consultas[i], &filtro)) {
            encontradas++;
            total += consultas[i].valor;
            escreverConsulta(arquivo, encontradas, &consultas[i],
                             pacientes, quantidadePacientes,
                             dentistas, quantidadeDentistas);
        }
    }

    fprintf(arquivo, "\nTOTAL DE CONSULTAS: %d\n", encontradas);
    fprintf(arquivo, "VALOR TOTAL COBRADO: R$ %.2f\n", total);

    fclose(arquivo);

    printf("\nRelatorio gerado com sucesso no arquivo %s (%d consulta(s)).\n",
           nomeArquivo, encontradas);
}
