#ifndef ALUNO_H
#define ALUNO_H

// Constantes: mudando aqui, muda no projeto todo
#define MAX_ALUNOS 100
#define TAM_NOME 50
#define QTD_NOTAS 3

// Struct que representa um aluno (typedef permite escrever so "Aluno")
typedef struct {
    int ra;
    char nome[TAM_NOME];
    float notas[QTD_NOTAS];
    float media;
} Aluno;

// Leitura de dados com validacao
void limparBuffer();
int lerInteiro();
float lerNota();
void lerNome(char nome[]);

// Funcoes basicas do aluno
void calcularMedia(Aluno *a);
char *situacao(float media);
void calcularMediasDaTurma(Aluno lista[], int qtd, float medias[]);
void mostrarAluno(Aluno a);
void listarAlunos(Aluno lista[], int qtd);

// Opcoes do menu
void cadastrarAluno(Aluno lista[], int *qtd);
void alterarNome(Aluno lista[], int qtd);
void alterarNotas(Aluno lista[], int qtd);
void excluirAluno(Aluno lista[], int *qtd);
void pesquisarPorRA(Aluno lista[], int qtd);
void pesquisarPorNome(Aluno lista[], int qtd);
void mostrarRanking(Aluno lista[], int qtd);
void boletimTurma(Aluno lista[], int qtd);

#endif
