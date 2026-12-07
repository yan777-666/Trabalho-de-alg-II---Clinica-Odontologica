#ifndef STRUCTS_H
#define STRUCTS_H

#define TAM_CPF 15
#define TAM_NOME 100
#define TAM_DATA 11
#define TAM_HORA 6
#define TAM_TELEFONE 20
#define TAM_ESPECIALIDADE 100
#define TAM_PROCEDIMENTO 60

/* Estrutura 1: pacientes (campo unico: cpf) */
typedef struct {
    char cpf[TAM_CPF];
    char nome[TAM_NOME];
    char dataNascimento[TAM_DATA];
    char telefone[TAM_TELEFONE];
    int convenio;               /* 1 = possui convenio, 0 = nao possui */
} Paciente;

/* Estrutura 2: dentistas (campo unico: cro) */
typedef struct {
    int cro;
    char nome[TAM_NOME];
    char especialidade[TAM_ESPECIALIDADE];
    char telefone[TAM_TELEFONE];
    float valorConsulta;
} Dentista;

/* Estrutura 3: consultas (relaciona paciente e dentista; campo unico: idConsulta) */
typedef struct {
    int idConsulta;
    char cpfPaciente[TAM_CPF];
    int croDentista;
    char dataConsulta[TAM_DATA];
    char horario[TAM_HORA];
    char procedimento[TAM_PROCEDIMENTO];
    float valor;
} Consulta;

#endif
