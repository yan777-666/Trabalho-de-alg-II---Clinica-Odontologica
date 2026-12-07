#include <stdio.h>
#include <string.h>
#include "pacientes.h"
#include "entrada.h"
#include "memoria.h"

int buscarPaciente(const Paciente *pacientes, int quantidade, const char *cpf) {
    int i;

    for (i = 0; i < quantidade; i++) {
        if (strcmp(pacientes[i].cpf, cpf) == 0) {
            return i;
        }
    }

    return -1;
}

void imprimirPaciente(const Paciente *paciente) {
    printf("CPF: %s\n", paciente->cpf);
    printf("Nome: %s\n", paciente->nome);
    printf("Data de nascimento: %s\n", paciente->dataNascimento);
    printf("Telefone: %s\n", paciente->telefone);
    printf("Convenio: %s\n", paciente->convenio ? "Sim" : "Nao");
}

/* Le os campos editaveis (todos menos o CPF). So altera o paciente se tudo for valido. */
static int lerDadosPaciente(Paciente *paciente) {
    Paciente temp = *paciente;

    if (!lerTexto("Nome: ", temp.nome, TAM_NOME)) {
        printf("\nNome invalido!\n");
        return 0;
    }

    if (!lerData("Data de nascimento (DD/MM/AAAA): ", temp.dataNascimento)) {
        printf("\nData invalida!\n");
        return 0;
    }

    if (!lerTexto("Telefone: ", temp.telefone, TAM_TELEFONE)) {
        printf("\nTelefone invalido!\n");
        return 0;
    }

    if (!lerInteiro("Possui convenio? (1 - Sim, 0 - Nao): ", &temp.convenio) ||
        temp.convenio > 1) {
        printf("\nOpcao de convenio invalida!\n");
        return 0;
    }

    *paciente = temp;
    return 1;
}

void cadastrarPaciente(Paciente **pacientes, int *quantidade, int *capacidade) {
    Paciente novo;
    void *temp;

    memset(&novo, 0, sizeof(Paciente));

    printf("\n--- CADASTRAR PACIENTE ---\n");

    if (!lerCPF("CPF (11 numeros): ", novo.cpf)) {
        printf("\nCPF invalido!\n");
        return;
    }

    if (buscarPaciente(*pacientes, *quantidade, novo.cpf) != -1) {
        printf("\nJa existe um paciente cadastrado com esse CPF!\n");
        return;
    }

    if (!lerDadosPaciente(&novo)) {
        return;
    }

    temp = garantirEspaco(*pacientes, sizeof(Paciente), *quantidade, capacidade);

    if (temp == NULL) {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    *pacientes = (Paciente *)temp;
    (*pacientes)[*quantidade] = novo;
    (*quantidade)++;

    printf("\nPaciente cadastrado com sucesso!\n");
}

void consultarPaciente(const Paciente *pacientes, int quantidade) {
    char cpf[TAM_CPF];
    char nome[TAM_NOME];
    int opcao;
    int indice;
    int i;
    int encontrados = 0;

    if (quantidade == 0) {
        printf("\nNenhum paciente cadastrado!\n");
        return;
    }

    printf("\n--- CONSULTAR PACIENTE ---\n");
    printf("1 - Buscar por CPF\n");
    printf("2 - Buscar por nome (ou parte do nome)\n");
    opcao = lerOpcao("Escolha: ");

    if (opcao == 1) {
        if (!lerCPF("CPF: ", cpf)) {
            printf("\nCPF invalido!\n");
            return;
        }

        indice = buscarPaciente(pacientes, quantidade, cpf);

        if (indice == -1) {
            printf("\nPaciente nao encontrado!\n");
            return;
        }

        printf("\n");
        imprimirPaciente(&pacientes[indice]);
    } else if (opcao == 2) {
        if (!lerTexto("Nome: ", nome, TAM_NOME)) {
            printf("\nNome invalido!\n");
            return;
        }

        for (i = 0; i < quantidade; i++) {
            if (contemTexto(pacientes[i].nome, nome)) {
                printf("\n");
                imprimirPaciente(&pacientes[i]);
                encontrados++;
            }
        }

        if (encontrados == 0) {
            printf("\nNenhum paciente encontrado!\n");
        }
    } else {
        printf("\nOpcao invalida!\n");
    }
}

void atualizarPaciente(Paciente *pacientes, int quantidade) {
    char cpf[TAM_CPF];
    int indice;

    if (quantidade == 0) {
        printf("\nNenhum paciente cadastrado!\n");
        return;
    }

    printf("\n--- ALTERAR PACIENTE ---\n");

    if (!lerCPF("CPF do paciente: ", cpf)) {
        printf("\nCPF invalido!\n");
        return;
    }

    indice = buscarPaciente(pacientes, quantidade, cpf);

    if (indice == -1) {
        printf("\nPaciente nao encontrado!\n");
        return;
    }

    printf("\nDados atuais:\n");
    imprimirPaciente(&pacientes[indice]);
    printf("\nDigite os novos dados (o CPF nao pode ser alterado):\n");

    if (lerDadosPaciente(&pacientes[indice])) {
        printf("\nPaciente atualizado com sucesso!\n");
    }
}

void excluirPaciente(Paciente **pacientes, int *quantidade, int *capacidade,
                     const Consulta *consultas, int quantidadeConsultas) {
    char cpf[TAM_CPF];
    int indice;
    int i;

    if (*quantidade == 0) {
        printf("\nNenhum paciente cadastrado!\n");
        return;
    }

    printf("\n--- REMOVER PACIENTE ---\n");

    if (!lerCPF("CPF do paciente: ", cpf)) {
        printf("\nCPF invalido!\n");
        return;
    }

    indice = buscarPaciente(*pacientes, *quantidade, cpf);

    if (indice == -1) {
        printf("\nPaciente nao encontrado!\n");
        return;
    }

    for (i = 0; i < quantidadeConsultas; i++) {
        if (strcmp(consultas[i].cpfPaciente, cpf) == 0) {
            printf("\nPaciente possui consulta cadastrada e nao pode ser removido!\n");
            return;
        }
    }

    for (i = indice; i < *quantidade - 1; i++) {
        (*pacientes)[i] = (*pacientes)[i + 1];
    }

    (*quantidade)--;
    *pacientes = (Paciente *)liberarExcesso(*pacientes, sizeof(Paciente),
                                            *quantidade, capacidade);

    printf("\nPaciente removido com sucesso!\n");
}

void listarPacientes(const Paciente *pacientes, int quantidade, int capacidade) {
    int i;

    if (quantidade == 0) {
        printf("\nNenhum paciente cadastrado!\n");
        return;
    }

    printf("\n--- LISTA DE PACIENTES ---\n");

    for (i = 0; i < quantidade; i++) {
        printf("\nPaciente %d\n", i + 1);
        imprimirPaciente(&pacientes[i]);
    }

    mostrarMemoria("Pacientes", quantidade, capacidade);
}
