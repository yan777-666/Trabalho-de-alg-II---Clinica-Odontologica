#include <stdio.h>
#include <stdlib.h>
#include "arquivos.h"
#include "memoria.h"

#define ARQ_PACIENTES "pacientes.dat"
#define ARQ_DENTISTAS "dentistas.dat"
#define ARQ_CONSULTAS "consultas.dat"

static void *carregarVetor(const char *nomeArquivo, size_t tamElemento,
                           int *quantidade, int *capacidade) {
    FILE *arquivo;
    long tamanho;
    int total = 0;
    void *vetor;

    *quantidade = 0;
    arquivo = fopen(nomeArquivo, "rb");

    if (arquivo != NULL) {
        fseek(arquivo, 0, SEEK_END);
        tamanho = ftell(arquivo);
        rewind(arquivo);

        if (tamanho > 0) {
            total = (int)(tamanho / (long)tamElemento);
        }
    }

    *capacidade = total + FOLGA;
    vetor = malloc((size_t)(*capacidade) * tamElemento);

    if (vetor == NULL) {
        if (arquivo != NULL) {
            fclose(arquivo);
        }
        return NULL;
    }

    if (arquivo != NULL) {
        *quantidade = (int)fread(vetor, tamElemento, (size_t)total, arquivo);
        fclose(arquivo);
    }

    return vetor;
}

static int salvarVetor(const char *nomeArquivo, const void *vetor,
                       size_t tamElemento, int quantidade) {
    FILE *arquivo = fopen(nomeArquivo, "wb");

    if (arquivo == NULL) {
        return 0;
    }

    if (quantidade > 0 &&
        fwrite(vetor, tamElemento, (size_t)quantidade, arquivo) != (size_t)quantidade) {
        fclose(arquivo);
        return 0;
    }

    fclose(arquivo);
    return 1;
}

int carregarPacientes(Paciente **pacientes, int *quantidade, int *capacidade) {
    *pacientes = (Paciente *)carregarVetor(ARQ_PACIENTES, sizeof(Paciente),
                                           quantidade, capacidade);
    return *pacientes != NULL;
}

int carregarDentistas(Dentista **dentistas, int *quantidade, int *capacidade) {
    *dentistas = (Dentista *)carregarVetor(ARQ_DENTISTAS, sizeof(Dentista),
                                           quantidade, capacidade);
    return *dentistas != NULL;
}

int carregarConsultas(Consulta **consultas, int *quantidade, int *capacidade) {
    *consultas = (Consulta *)carregarVetor(ARQ_CONSULTAS, sizeof(Consulta),
                                           quantidade, capacidade);
    return *consultas != NULL;
}

int salvarPacientes(const Paciente *pacientes, int quantidade) {
    return salvarVetor(ARQ_PACIENTES, pacientes, sizeof(Paciente), quantidade);
}

int salvarDentistas(const Dentista *dentistas, int quantidade) {
    return salvarVetor(ARQ_DENTISTAS, dentistas, sizeof(Dentista), quantidade);
}

int salvarConsultas(const Consulta *consultas, int quantidade) {
    return salvarVetor(ARQ_CONSULTAS, consultas, sizeof(Consulta), quantidade);
}
