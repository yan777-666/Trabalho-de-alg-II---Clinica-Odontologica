SISTEMA DE GERENCIAMENTO DE CLINICA ODONTOLOGICA
FACOM32201 - Algoritmos e Programacao II - Turma 2026-2
Prof. Dr. Thiago Pirola Ribeiro
ENTREGA FINAL

=====================================================================
INTEGRANTES (nome completo e matricula)
=====================================================================
Nicolas Nogueira Santos Mesquita ........ Matricula: 12521BSI260
Eduardo Henrique Arantes Silva Sampaio .. Matricula: 12321BSI311
Matheus Augusto da Silva Marinho ........ Matricula: 12521BSI253
Yan Martins de Oliveira ................. Matricula: 12521BSI214
Luca Martins Trindade ................... Matricula: 12521BSI229

=====================================================================
DESCRICAO
=====================================================================
Programa em C (console) que gerencia uma clinica odontologica com tres
estruturas relacionadas:

  Estrutura 1 - Paciente  (cpf [unico], nome, dataNascimento, telefone,
                           convenio)
  Estrutura 2 - Dentista  (cro [unico], nome, especialidade, telefone,
                           valorConsulta)
  Estrutura 3 - Consulta  (idConsulta [unico], cpfPaciente, croDentista,
                           dataConsulta, horario, procedimento, valor)

A Consulta relaciona um Paciente a um Dentista. Um paciente pode ser
atendido pelo mesmo dentista varias vezes.

=====================================================================
COMO COMPILAR (Visual Studio Code, Windows 11 ou Linux, com GCC)
=====================================================================
1. Abra a pasta do projeto no VS Code (File > Open Folder).
2. Pressione Ctrl+Shift+B (tarefa "Compilar sistema odontologico",
   definida em .vscode/tasks.json).

Ou, em um terminal aberto NA PASTA DO PROJETO:

  gcc -Wall -Wextra -std=c11 main.c entrada.c memoria.c pacientes.c dentistas.c consultas.c relatorios.c arquivos.c -o sistema

O programa compila sem erros e sem warnings.

=====================================================================
COMO EXECUTAR
=====================================================================
IMPORTANTE: execute o programa a partir da pasta do projeto, pois os
arquivos de dados (.dat) sao lidos e gravados na pasta atual.

  Linux:    ./sistema
  Windows:  .\sistema.exe

=====================================================================
ARQUIVOS DO PROJETO
=====================================================================
main.c            Menus e fluxo principal (so o necessario para menus
                  e estruturas; todo o resto esta em funcoes).
structs.h         Definicao das 3 estruturas.
memoria.c/.h      Alocacao dinamica: constante FOLGA (=5), realocacao
                  ao crescer e ao encolher o vetor.
entrada.c/.h      Leitura segura do teclado e validacoes (CPF, data,
                  horario, numeros), data atual e busca de texto.
pacientes.c/.h    CRUD e listagem de pacientes.
dentistas.c/.h    CRUD e listagem de dentistas.
consultas.c/.h    CRUD e listagem de consultas.
relatorios.c/.h   Item (f) consultas por caracteristica e item (g)
                  relatorios em arquivo texto.
arquivos.c/.h     Persistencia em arquivos binarios.
.vscode/tasks.json Tarefa de compilacao do VS Code.

ARQUIVOS DE DADOS PRE-PREENCHIDOS (gerados pela execucao do programa):
  pacientes.dat  - 12 pacientes
  dentistas.dat  - 11 dentistas
  consultas.dat  - 16 consultas
Se estes arquivos forem apagados, o programa inicia vazio e cria novos
arquivos ao sair.

=====================================================================
ATENDIMENTO AOS REQUISITOS
=====================================================================
- Vetores de estruturas, um arquivo binario por vetor.
- Persistencia: os dados sao carregados dos .dat ao iniciar e gravados
  ao SAIR do programa pela opcao 0 do menu principal (nao feche a janela
  sem sair pelo menu, senao as alteracoes da sessao nao serao salvas).
- Alocacao dinamica (malloc/realloc/free) com ponteiros. Cada vetor e um
  ponteiro com sua quantidade e sua capacidade. A capacidade mantem
  sempre entre 0 e FOLGA (5) posicoes livres:
    * ao carregar: capacidade = registros + FOLGA;
    * ao incluir com o vetor cheio: realoca para registros + 1 + FOLGA;
    * ao remover: se sobrarem mais de FOLGA posicoes livres, reduz o
      vetor para registros + FOLGA.
  A constante FOLGA esta em memoria.h. As listagens exibem a linha
  "[Memoria]" com registros, capacidade e posicoes livres.
- Sem variaveis globais.
- Menu principal:
    1 Pacientes (cadastrar, consultar, alterar, remover)
    2 Dentistas (cadastrar, consultar, alterar, remover)
    3 Consultas (cadastrar, consultar, alterar, remover, listar)
    4 Listar todos os pacientes
    5 Listar todos os dentistas
    6 Mostrar consultas por caracteristica (3 opcoes: data, CPF do
      paciente, CRO do dentista), exibindo dados do paciente e do
      dentista relacionados
    7 Gerar relatorio de consultas em arquivo texto (3 opcoes):
        1 - consultas de uma data ate hoje  -> relatorio_periodo.txt
        2 - consultas de um dentista (CRO)  -> relatorio_dentista.txt
        3 - consultas de um procedimento    -> relatorio_procedimento.txt
      Cada consulta traz todos os dados do paciente e do dentista.
    0 Sair (salva os dados)
- Consultas aos cadastros: pacientes por CPF ou nome; dentistas por CRO,
  nome ou especialidade; consultas por ID. Alteracoes e remocoes sao
  feitas a partir do CPF, CRO ou ID digitado (campos unicos, que nao
  podem ser alterados).
- Restricoes:
    * nao permite CPF, CRO ou ID de consulta repetidos;
    * so cadastra/altera consulta para paciente e dentista existentes;
    * nao remove paciente ou dentista que apareca em alguma consulta;
    * um dentista nao pode ter duas consultas na mesma data e horario.

=====================================================================
DICAS PARA TESTE
=====================================================================
- CPF pode ser digitado com ou sem pontuacao (11 numeros); e gravado
  como 000.000.000-00. Datas: DD/MM/AAAA. Horario: HH:MM.
- Paciente SEM consultas (pode ser removido): CPF 303.404.505-67.
- Paciente COM consultas (remocao bloqueada): CPF 111.222.333-44.
- Dentista SEM consultas (pode ser removido): CRO 12999.
- Dentista COM consultas (remocao bloqueada): CRO 10234.
- Relatorio a partir de uma data: use uma data anterior a de hoje, por
  exemplo 01/10/2026.
- Os .dat sao gerados para Windows/Linux de 64 bits (GCC). Nao misture
  .dat gerados por versoes anteriores do programa (a estrutura mudou).
