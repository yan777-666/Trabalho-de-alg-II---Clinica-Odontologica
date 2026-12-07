#include <stdio.h>
#include <string.h>
#include "dentistas.h"
#include "entrada.h"
#include "memoria.h"

int buscarDentistaCRO(const Dentista *dentistas, int quantidade, int cro) {
    int i;

    for (i = 0; i < quantidade; i++) {
        if (dentistas[i].cro == cro) {
            return i;
        }
    }

    return -1;
}

void imprimirDentista(const Dentista *dentista) {
    printf("CRO: %d\n", dentista->cro);
    printf("Nome: %s\n", dentista->nome);
    printf("Especialidade: %s\n", dentista->especialidade);
    printf("Telefone: %s\n", dentista->telefone);
    printf("Valor da consulta: R$ %.2f\n", dentista->valorConsulta);
}

/* Le os campos editaveis (todos menos o CRO). So altera o dentista se tudo for valido. */
static int lerDadosDentista(Dentista *dentista) {
    Dentista temp = *dentista;

    if (!lerTexto("Nome: ", temp.nome, TAM_NOME)) {
        printf("\nNome invalido!\n");
        return 0;
    }

    if (!lerTexto("Especialidade: ", temp.especialidade, TAM_ESPECIALIDADE)) {
        printf("\nEspecialidade invalida!\n");
        return 0;
    }

    if (!lerTexto("Telefone: ", temp.telefone, TAM_TELEFONE)) {
        printf("\nTelefone invalido!\n");
        return 0;
    }

    if (!lerReal("Valor da consulta (R$): ", &temp.valorConsulta)) {
        printf("\nValor invalido!\n");
        return 0;
    }

    *dentista = temp;
    return 1;
}

void cadastrarDentista(Dentista **dentistas, int *quantidade, int *capacidade) {
    Dentista novo;
    void *temp;

    memset(&novo, 0, sizeof(Dentista));

    printf("\n--- CADASTRAR DENTISTA ---\n");

    if (!lerInteiro("CRO: ", &novo.cro) || novo.cro <= 0) {
        printf("\nCRO invalido!\n");
        return;
    }

    if (buscarDentistaCRO(*dentistas, *quantidade, novo.cro) != -1) {
        printf("\nJa existe um dentista cadastrado com esse CRO!\n");
        return;
    }

    if (!lerDadosDentista(&novo)) {
        return;
    }

    temp = garantirEspaco(*dentistas, sizeof(Dentista), *quantidade, capacidade);

    if (temp == NULL) {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    *dentistas = (Dentista *)temp;
    (*dentistas)[*quantidade] = novo;
    (*quantidade)++;

    printf("\nDentista cadastrado com sucesso!\n");
}

void consultarDentista(const Dentista *dentistas, int quantidade) {
    char texto[TAM_NOME];
    int opcao;
    int cro;
    int indice;
    int i;
    int encontrados = 0;

    if (quantidade == 0) {
        printf("\nNenhum dentista cadastrado!\n");
        return;
    }

    printf("\n--- CONSULTAR DENTISTA ---\n");
    printf("1 - Buscar por CRO\n");
    printf("2 - Buscar por nome (ou parte do nome)\n");
    printf("3 - Buscar por especialidade\n");
    opcao = lerOpcao("Escolha: ");

    if (opcao == 1) {
        if (!lerInteiro("CRO: ", &cro)) {
            printf("\nCRO invalido!\n");
            return;
        }

        indice = buscarDentistaCRO(dentistas, quantidade, cro);

        if (indice == -1) {
            printf("\nDentista nao encontrado!\n");
            return;
        }

        printf("\n");
        imprimirDentista(&dentistas[indice]);
    } else if (opcao == 2 || opcao == 3) {
        if (!lerTexto(opcao == 2 ? "Nome: " : "Especialidade: ", texto, TAM_NOME)) {
            printf("\nEntrada invalida!\n");
            return;
        }

        for (i = 0; i < quantidade; i++) {
            if ((opcao == 2 && contemTexto(dentistas[i].nome, texto)) ||
                (opcao == 3 && contemTexto(dentistas[i].especialidade, texto))) {
                printf("\n");
                imprimirDentista(&dentistas[i]);
                encontrados++;
            }
        }

        if (encontrados == 0) {
            printf("\nNenhum dentista encontrado!\n");
        }
    } else {
        printf("\nOpcao invalida!\n");
    }
}

void alterarDentista(Dentista *dentistas, int quantidade) {
    int cro;
    int indice;

    if (quantidade == 0) {
        printf("\nNenhum dentista cadastrado!\n");
        return;
    }

    printf("\n--- ALTERAR DENTISTA ---\n");

    if (!lerInteiro("CRO do dentista: ", &cro)) {
        printf("\nCRO invalido!\n");
        return;
    }

    indice = buscarDentistaCRO(dentistas, quantidade, cro);

    if (indice == -1) {
        printf("\nDentista nao encontrado!\n");
        return;
    }

    printf("\nDados atuais:\n");
    imprimirDentista(&dentistas[indice]);
    printf("\nDigite os novos dados (o CRO nao pode ser alterado):\n");

    if (lerDadosDentista(&dentistas[indice])) {
        printf("\nDentista atualizado com sucesso!\n");
    }
}

void removerDentista(Dentista **dentistas, int *quantidade, int *capacidade,
                     const Consulta *consultas, int quantidadeConsultas) {
    int cro;
    int indice;
    int i;

    if (*quantidade == 0) {
        printf("\nNenhum dentista cadastrado!\n");
        return;
    }

    printf("\n--- REMOVER DENTISTA ---\n");

    if (!lerInteiro("CRO do dentista: ", &cro)) {
        printf("\nCRO invalido!\n");
        return;
    }

    indice = buscarDentistaCRO(*dentistas, *quantidade, cro);

    if (indice == -1) {
        printf("\nDentista nao encontrado!\n");
        return;
    }

    for (i = 0; i < quantidadeConsultas; i++) {
        if (consultas[i].croDentista == cro) {
            printf("\nDentista possui consulta cadastrada e nao pode ser removido!\n");
            return;
        }
    }

    for (i = indice; i < *quantidade - 1; i++) {
        (*dentistas)[i] = (*dentistas)[i + 1];
    }

    (*quantidade)--;
    *dentistas = (Dentista *)liberarExcesso(*dentistas, sizeof(Dentista),
                                            *quantidade, capacidade);

    printf("\nDentista removido com sucesso!\n");
}

void listarDentistas(const Dentista *dentistas, int quantidade, int capacidade) {
    int i;

    if (quantidade == 0) {
        printf("\nNenhum dentista cadastrado!\n");
        return;
    }

    printf("\n--- LISTA DE DENTISTAS ---\n");

    for (i = 0; i < quantidade; i++) {
        printf("\nDentista %d\n", i + 1);
        imprimirDentista(&dentistas[i]);
    }

    mostrarMemoria("Dentistas", quantidade, capacidade);
}
