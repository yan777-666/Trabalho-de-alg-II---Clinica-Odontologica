#include <stdio.h>
#include <string.h>
#include "consultas.h"
#include "pacientes.h"
#include "dentistas.h"
#include "entrada.h"
#include "memoria.h"

int buscarConsulta(const Consulta *consultas, int quantidade, int idConsulta) {
    int i;

    for (i = 0; i < quantidade; i++) {
        if (consultas[i].idConsulta == idConsulta) {
            return i;
        }
    }

    return -1;
}

/* Verifica se o dentista ja tem outra consulta na mesma data e horario */
static int existeConflito(const Consulta *consultas, int quantidade, int cro,
                          const char *data, const char *horario, int idIgnorar) {
    int i;

    for (i = 0; i < quantidade; i++) {
        if (consultas[i].idConsulta != idIgnorar &&
            consultas[i].croDentista == cro &&
            strcmp(consultas[i].dataConsulta, data) == 0 &&
            strcmp(consultas[i].horario, horario) == 0) {
            return 1;
        }
    }

    return 0;
}

void imprimirConsulta(const Consulta *consulta,
                      const Paciente *pacientes, int quantidadePacientes,
                      const Dentista *dentistas, int quantidadeDentistas) {
    int iPaciente = buscarPaciente(pacientes, quantidadePacientes, consulta->cpfPaciente);
    int iDentista = buscarDentistaCRO(dentistas, quantidadeDentistas, consulta->croDentista);

    printf("ID da consulta: %d\n", consulta->idConsulta);
    printf("Data: %s   Horario: %s\n", consulta->dataConsulta, consulta->horario);
    printf("Procedimento: %s\n", consulta->procedimento);
    printf("Valor cobrado: R$ %.2f\n", consulta->valor);
    printf("Paciente: %s (CPF %s)\n",
           iPaciente != -1 ? pacientes[iPaciente].nome : "(nao encontrado)",
           consulta->cpfPaciente);
    printf("Dentista: %s (CRO %d)\n",
           iDentista != -1 ? dentistas[iDentista].nome : "(nao encontrado)",
           consulta->croDentista);
}

/* Le e valida os campos editaveis (todos menos o ID). So altera a consulta se tudo for valido. */
static int lerDadosConsulta(Consulta *consulta,
                            const Consulta *consultas, int quantidade,
                            const Paciente *pacientes, int quantidadePacientes,
                            const Dentista *dentistas, int quantidadeDentistas) {
    Consulta temp = *consulta;

    if (!lerCPF("CPF do paciente: ", temp.cpfPaciente)) {
        printf("\nCPF invalido!\n");
        return 0;
    }

    if (buscarPaciente(pacientes, quantidadePacientes, temp.cpfPaciente) == -1) {
        printf("\nPaciente nao cadastrado! Cadastre o paciente antes.\n");
        return 0;
    }

    if (!lerInteiro("CRO do dentista: ", &temp.croDentista)) {
        printf("\nCRO invalido!\n");
        return 0;
    }

    if (buscarDentistaCRO(dentistas, quantidadeDentistas, temp.croDentista) == -1) {
        printf("\nDentista nao cadastrado! Cadastre o dentista antes.\n");
        return 0;
    }

    if (!lerData("Data da consulta (DD/MM/AAAA): ", temp.dataConsulta)) {
        printf("\nData invalida!\n");
        return 0;
    }

    if (!lerHorario("Horario (HH:MM): ", temp.horario)) {
        printf("\nHorario invalido!\n");
        return 0;
    }

    if (existeConflito(consultas, quantidade, temp.croDentista,
                       temp.dataConsulta, temp.horario, temp.idConsulta)) {
        printf("\nEsse dentista ja possui consulta nessa data e horario!\n");
        return 0;
    }

    if (!lerTexto("Procedimento: ", temp.procedimento, TAM_PROCEDIMENTO)) {
        printf("\nProcedimento invalido!\n");
        return 0;
    }

    if (!lerReal("Valor cobrado (R$): ", &temp.valor)) {
        printf("\nValor invalido!\n");
        return 0;
    }

    *consulta = temp;
    return 1;
}

void cadastrarConsulta(Consulta **consultas, int *quantidade, int *capacidade,
                       const Paciente *pacientes, int quantidadePacientes,
                       const Dentista *dentistas, int quantidadeDentistas) {
    Consulta nova;
    void *temp;

    if (quantidadePacientes == 0 || quantidadeDentistas == 0) {
        printf("\nCadastre pelo menos um paciente e um dentista primeiro!\n");
        return;
    }

    memset(&nova, 0, sizeof(Consulta));

    printf("\n--- CADASTRAR CONSULTA ---\n");

    if (!lerInteiro("ID da consulta: ", &nova.idConsulta) || nova.idConsulta <= 0) {
        printf("\nID invalido!\n");
        return;
    }

    if (buscarConsulta(*consultas, *quantidade, nova.idConsulta) != -1) {
        printf("\nJa existe uma consulta cadastrada com esse ID!\n");
        return;
    }

    if (!lerDadosConsulta(&nova, *consultas, *quantidade,
                          pacientes, quantidadePacientes,
                          dentistas, quantidadeDentistas)) {
        return;
    }

    temp = garantirEspaco(*consultas, sizeof(Consulta), *quantidade, capacidade);

    if (temp == NULL) {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    *consultas = (Consulta *)temp;
    (*consultas)[*quantidade] = nova;
    (*quantidade)++;

    printf("\nConsulta cadastrada com sucesso!\n");
}

void consultarConsulta(const Consulta *consultas, int quantidade,
                       const Paciente *pacientes, int quantidadePacientes,
                       const Dentista *dentistas, int quantidadeDentistas) {
    int id;
    int indice;

    if (quantidade == 0) {
        printf("\nNenhuma consulta cadastrada!\n");
        return;
    }

    printf("\n--- CONSULTAR CONSULTA ---\n");

    if (!lerInteiro("ID da consulta: ", &id)) {
        printf("\nID invalido!\n");
        return;
    }

    indice = buscarConsulta(consultas, quantidade, id);

    if (indice == -1) {
        printf("\nConsulta nao encontrada!\n");
        return;
    }

    printf("\n");
    imprimirConsulta(&consultas[indice], pacientes, quantidadePacientes,
                     dentistas, quantidadeDentistas);
}

void atualizarConsulta(Consulta *consultas, int quantidade,
                       const Paciente *pacientes, int quantidadePacientes,
                       const Dentista *dentistas, int quantidadeDentistas) {
    int id;
    int indice;

    if (quantidade == 0) {
        printf("\nNenhuma consulta cadastrada!\n");
        return;
    }

    printf("\n--- ALTERAR CONSULTA ---\n");

    if (!lerInteiro("ID da consulta: ", &id)) {
        printf("\nID invalido!\n");
        return;
    }

    indice = buscarConsulta(consultas, quantidade, id);

    if (indice == -1) {
        printf("\nConsulta nao encontrada!\n");
        return;
    }

    printf("\nDados atuais:\n");
    imprimirConsulta(&consultas[indice], pacientes, quantidadePacientes,
                     dentistas, quantidadeDentistas);
    printf("\nDigite os novos dados (o ID nao pode ser alterado):\n");

    if (lerDadosConsulta(&consultas[indice], consultas, quantidade,
                         pacientes, quantidadePacientes,
                         dentistas, quantidadeDentistas)) {
        printf("\nConsulta atualizada com sucesso!\n");
    }
}

void excluirConsulta(Consulta **consultas, int *quantidade, int *capacidade) {
    int id;
    int indice;
    int i;

    if (*quantidade == 0) {
        printf("\nNenhuma consulta cadastrada!\n");
        return;
    }

    printf("\n--- REMOVER CONSULTA ---\n");

    if (!lerInteiro("ID da consulta: ", &id)) {
        printf("\nID invalido!\n");
        return;
    }

    indice = buscarConsulta(*consultas, *quantidade, id);

    if (indice == -1) {
        printf("\nConsulta nao encontrada!\n");
        return;
    }

    for (i = indice; i < *quantidade - 1; i++) {
        (*consultas)[i] = (*consultas)[i + 1];
    }

    (*quantidade)--;
    *consultas = (Consulta *)liberarExcesso(*consultas, sizeof(Consulta),
                                            *quantidade, capacidade);

    printf("\nConsulta removida com sucesso!\n");
}

void listarConsultas(const Consulta *consultas, int quantidade, int capacidade,
                     const Paciente *pacientes, int quantidadePacientes,
                     const Dentista *dentistas, int quantidadeDentistas) {
    int i;

    if (quantidade == 0) {
        printf("\nNenhuma consulta cadastrada!\n");
        return;
    }

    printf("\n--- LISTA DE CONSULTAS ---\n");

    for (i = 0; i < quantidade; i++) {
        printf("\nConsulta %d\n", i + 1);
        imprimirConsulta(&consultas[i], pacientes, quantidadePacientes,
                         dentistas, quantidadeDentistas);
    }

    mostrarMemoria("Consultas", quantidade, capacidade);
}
