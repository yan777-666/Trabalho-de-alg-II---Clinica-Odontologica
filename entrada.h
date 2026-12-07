#ifndef ENTRADA_H
#define ENTRADA_H

int lerLinha(char *destino, int tamanho);
int lerTexto(const char *rotulo, char *destino, int tamanho);
int lerInteiro(const char *rotulo, int *valor);
int lerReal(const char *rotulo, float *valor);
int lerOpcao(const char *rotulo);
int lerCPF(const char *rotulo, char *cpf);
int lerData(const char *rotulo, char *data);
int lerHorario(const char *rotulo, char *horario);

int dataValida(const char *data);
int dataParaNumero(const char *data);
void dataAtual(char *destino);
int contemTexto(const char *texto, const char *trecho);

#endif
