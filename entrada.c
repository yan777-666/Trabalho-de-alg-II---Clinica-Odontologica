#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <time.h>
#include "entrada.h"

#define TAM_BUFFER 256

static void removerEspacosBordas(char *texto) {
    int inicio = 0;
    int fim = (int)strlen(texto);
    int i;

    while (fim > 0 && isspace((unsigned char)texto[fim - 1])) {
        fim--;
    }
    texto[fim] = '\0';

    while (texto[inicio] != '\0' && isspace((unsigned char)texto[inicio])) {
        inicio++;
    }

    if (inicio > 0) {
        for (i = 0; texto[inicio + i] != '\0'; i++) {
            texto[i] = texto[inicio + i];
        }
        texto[i] = '\0';
    }
}

/* Le uma linha inteira do teclado. Retorna 0 se a entrada acabou (EOF). */
int lerLinha(char *destino, int tamanho) {
    char buffer[TAM_BUFFER];
    int tam;
    int c;
    int i;

    fflush(stdout);

    if (fgets(buffer, TAM_BUFFER, stdin) == NULL) {
        destino[0] = '\0';
        return 0;
    }

    tam = (int)strlen(buffer);

    if (tam > 0 && buffer[tam - 1] == '\n') {
        buffer[tam - 1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF);
    }

    removerEspacosBordas(buffer);

    for (i = 0; i < tamanho - 1 && buffer[i] != '\0'; i++) {
        destino[i] = buffer[i];
    }
    destino[i] = '\0';

    return 1;
}

int lerTexto(const char *rotulo, char *destino, int tamanho) {
    printf("%s", rotulo);

    if (!lerLinha(destino, tamanho)) {
        return 0;
    }

    return destino[0] != '\0';
}

int lerInteiro(const char *rotulo, int *valor) {
    char buffer[32];
    char *fim;
    long numero;

    printf("%s", rotulo);

    if (!lerLinha(buffer, 32) || buffer[0] == '\0') {
        return 0;
    }

    numero = strtol(buffer, &fim, 10);

    if (*fim != '\0' || numero < 0 || numero > INT_MAX) {
        return 0;
    }

    *valor = (int)numero;
    return 1;
}

int lerReal(const char *rotulo, float *valor) {
    char buffer[32];
    char *fim;
    double numero;
    int i;

    printf("%s", rotulo);

    if (!lerLinha(buffer, 32) || buffer[0] == '\0') {
        return 0;
    }

    for (i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] == ',') {
            buffer[i] = '.';
        }
    }

    numero = strtod(buffer, &fim);

    if (*fim != '\0' || !(numero >= 0 && numero <= 1000000)) {
        return 0;
    }

    *valor = (float)numero;
    return 1;
}

/* Le a opcao de um menu. Retorna -1 se invalida e 0 se a entrada acabou. */
int lerOpcao(const char *rotulo) {
    char buffer[32];
    char *fim;
    long numero;

    printf("%s", rotulo);

    if (!lerLinha(buffer, 32)) {
        return 0;
    }

    numero = strtol(buffer, &fim, 10);

    if (buffer[0] == '\0' || *fim != '\0' || numero < 0 || numero > 1000) {
        return -1;
    }

    return (int)numero;
}

/* Aceita 11 digitos (com ou sem pontos e traco) e grava no formato 000.000.000-00 */
int lerCPF(const char *rotulo, char *cpf) {
    char buffer[64];
    char d[12];
    int n = 0;
    int i;

    printf("%s", rotulo);

    if (!lerLinha(buffer, 64)) {
        return 0;
    }

    for (i = 0; buffer[i] != '\0'; i++) {
        if (isdigit((unsigned char)buffer[i])) {
            if (n >= 11) {
                return 0;
            }
            d[n] = buffer[i];
            n++;
        } else if (buffer[i] != '.' && buffer[i] != '-') {
            return 0;
        }
    }

    if (n != 11) {
        return 0;
    }

    snprintf(cpf, 15, "%c%c%c.%c%c%c.%c%c%c-%c%c",
             d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7], d[8], d[9], d[10]);

    return 1;
}

int dataValida(const char *data) {
    int diasDoMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int dia, mes, ano, limite, i;

    if (strlen(data) != 10) {
        return 0;
    }

    for (i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (data[i] != '/') {
                return 0;
            }
        } else if (!isdigit((unsigned char)data[i])) {
            return 0;
        }
    }

    dia = (data[0] - '0') * 10 + (data[1] - '0');
    mes = (data[3] - '0') * 10 + (data[4] - '0');
    ano = (data[6] - '0') * 1000 + (data[7] - '0') * 100 +
          (data[8] - '0') * 10 + (data[9] - '0');

    if (ano < 1900 || ano > 2100 || mes < 1 || mes > 12) {
        return 0;
    }

    limite = diasDoMes[mes - 1];

    if (mes == 2 && ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0)) {
        limite = 29;
    }

    return dia >= 1 && dia <= limite;
}

int lerData(const char *rotulo, char *data) {
    char buffer[32];

    printf("%s", rotulo);

    if (!lerLinha(buffer, 32) || !dataValida(buffer)) {
        return 0;
    }

    strcpy(data, buffer);
    return 1;
}

int lerHorario(const char *rotulo, char *horario) {
    char buffer[32];
    int hora, minuto;

    printf("%s", rotulo);

    if (!lerLinha(buffer, 32)) {
        return 0;
    }

    if (strlen(buffer) != 5 || buffer[2] != ':' ||
        !isdigit((unsigned char)buffer[0]) || !isdigit((unsigned char)buffer[1]) ||
        !isdigit((unsigned char)buffer[3]) || !isdigit((unsigned char)buffer[4])) {
        return 0;
    }

    hora = (buffer[0] - '0') * 10 + (buffer[1] - '0');
    minuto = (buffer[3] - '0') * 10 + (buffer[4] - '0');

    if (hora > 23 || minuto > 59) {
        return 0;
    }

    strcpy(horario, buffer);
    return 1;
}

/* Converte DD/MM/AAAA para o numero AAAAMMDD, que pode ser comparado */
int dataParaNumero(const char *data) {
    int dia = (data[0] - '0') * 10 + (data[1] - '0');
    int mes = (data[3] - '0') * 10 + (data[4] - '0');
    int ano = (data[6] - '0') * 1000 + (data[7] - '0') * 100 +
              (data[8] - '0') * 10 + (data[9] - '0');

    return ano * 10000 + mes * 100 + dia;
}

void dataAtual(char *destino) {
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);
    char temp[64];
    int i;

    snprintf(temp, 64, "%02d/%02d/%04d",
             t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);

    for (i = 0; i < 10 && temp[i] != '\0'; i++) {
        destino[i] = temp[i];
    }
    destino[i] = '\0';
}

/* Busca um trecho dentro de um texto, sem diferenciar maiusculas de minusculas */
int contemTexto(const char *texto, const char *trecho) {
    int i, j;

    if (trecho[0] == '\0') {
        return 1;
    }

    for (i = 0; texto[i] != '\0'; i++) {
        j = 0;

        while (trecho[j] != '\0' && texto[i + j] != '\0' &&
               tolower((unsigned char)texto[i + j]) == tolower((unsigned char)trecho[j])) {
            j++;
        }

        if (trecho[j] == '\0') {
            return 1;
        }
    }

    return 0;
}
