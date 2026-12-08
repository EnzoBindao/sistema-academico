#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"
#include "../algoritmos/busca.h"
#include "../algoritmos/ordenacao.h"
#include "../persistencia/banco.h"

// Descarta o que sobrou no teclado ate o ENTER
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int lerInteiro() {
    int numero;

    // scanf retorna 1 quando conseguiu ler o numero
    while (scanf("%d", &numero) != 1) {
        if (feof(stdin)) exit(0);   // se a entrada do teclado acabar, fecha o programa
        printf("Valor invalido! Digite um numero: ");
        limparBuffer();
    }
    limparBuffer();
    return numero;
}

float lerNota() {
    float nota;

    while (scanf("%f", &nota) != 1 || nota < 0 || nota > 10) {
        if (feof(stdin)) exit(0);
        printf("Nota invalida! Digite um valor de 0 a 10: ");
        limparBuffer();
    }
    limparBuffer();
    return nota;
}

// fgets le o nome com espacos (scanf("%s") para no primeiro espaco)
void lerNome(char nome[]) {
    while (1) {
        if (fgets(nome, TAM_NOME, stdin) == NULL) exit(0);

        if (strchr(nome, '\n') == NULL) {
            limparBuffer();   // nome maior que o limite: joga fora o resto
        }
        nome[strcspn(nome, "\n")] = '\0';   // tira o ENTER do final

        // o apostrofo quebraria o comando SQL
        if (strlen(nome) > 0 && strchr(nome, '\'') == NULL) {
            return;
        }
        printf("Nome invalido! Digite novamente: ");
    }
}

// Recebe um ponteiro para alterar a media do aluno original
void calcularMedia(Aluno *a) {
    float soma = 0;
    int i;

    for (i = 0; i < QTD_NOTAS; i++) {
        soma = soma + a->notas[i];
    }
    a->media = soma / QTD_NOTAS;
}

char *situacao(float media) {
    if (media >= 6) {
        return "Aprovado";
    } else if (media >= 4) {
        return "Recuperacao";
    } else {
        return "Reprovado";
    }
}

void mostrarAluno(Aluno a) {
    printf("%-10d %-25s %5.1f %5.1f %5.1f %6.2f  %s\n",
           a.ra, a.nome, a.notas[0], a.notas[1], a.notas[2], a.media, situacao(a.media));
}

void mostrarCabecalho() {
    printf("\n%-10s %-25s %5s %5s %5s %6s  %s\n", "RA", "NOME", "N1", "N2", "N3", "MEDIA", "SITUACAO");
    printf("-------------------------------------------------------------------------\n");
}

void listarAlunos(Aluno lista[], int qtd) {
    int i;

    if (qtd == 0) {
        printf("Nenhum aluno cadastrado.\n");
        return;
    }

    ordenarPorNome(lista, qtd);
    mostrarCabecalho();
    for (i = 0; i < qtd; i++) {
        mostrarAluno(lista[i]);
    }
}

// qtd e ponteiro porque a funcao precisa aumentar a quantidade que esta na main
void cadastrarAluno(Aluno lista[], int *qtd) {
    Aluno novo;
    int i;

    if (*qtd == MAX_ALUNOS) {
        printf("Limite de alunos atingido!\n");
        return;
    }

    printf("RA: ");
    novo.ra = lerInteiro();
    if (novo.ra <= 0) {
        printf("RA invalido!\n");
        return;
    }
    if (buscaLinear(lista, *qtd, novo.ra) != -1) {
        printf("Ja existe um aluno com esse RA!\n");
        return;
    }

    printf("Nome: ");
    lerNome(novo.nome);

    for (i = 0; i < QTD_NOTAS; i++) {
        printf("Nota %d: ", i + 1);
        novo.notas[i] = lerNota();
    }
    calcularMedia(&novo);

    // primeiro salva no banco, depois coloca no array
    if (inserirNoBanco(novo)) {
        lista[*qtd] = novo;
        (*qtd)++;
        printf("Aluno cadastrado! Media: %.2f\n", novo.media);
    }
}

void alterarNome(Aluno lista[], int qtd) {
    int ra, pos;

    printf("RA do aluno: ");
    ra = lerInteiro();
    pos = buscaLinear(lista, qtd, ra);

    if (pos == -1) {
        printf("Aluno nao encontrado!\n");
        return;
    }

    printf("Nome atual: %s\n", lista[pos].nome);
    printf("Novo nome: ");
    lerNome(lista[pos].nome);

    if (atualizarNoBanco(lista[pos])) {
        printf("Nome alterado!\n");
    }
}

void alterarNotas(Aluno lista[], int qtd) {
    int ra, pos, i;

    printf("RA do aluno: ");
    ra = lerInteiro();
    pos = buscaLinear(lista, qtd, ra);

    if (pos == -1) {
        printf("Aluno nao encontrado!\n");
        return;
    }

    printf("Aluno: %s\n", lista[pos].nome);
    for (i = 0; i < QTD_NOTAS; i++) {
        printf("Nova nota %d: ", i + 1);
        lista[pos].notas[i] = lerNota();
    }
    calcularMedia(&lista[pos]);

    if (atualizarNoBanco(lista[pos])) {
        printf("Notas alteradas! Nova media: %.2f\n", lista[pos].media);
    }
}

void excluirAluno(Aluno lista[], int *qtd) {
    int ra, pos, i, confirma;

    printf("RA do aluno: ");
    ra = lerInteiro();
    pos = buscaLinear(lista, *qtd, ra);

    if (pos == -1) {
        printf("Aluno nao encontrado!\n");
        return;
    }

    printf("Excluir %s? (1 - Sim / 0 - Nao): ", lista[pos].nome);
    confirma = lerInteiro();
    if (confirma != 1) {
        printf("Exclusao cancelada.\n");
        return;
    }

    if (excluirDoBanco(ra)) {
        // puxa os alunos seguintes uma posicao para a esquerda
        for (i = pos; i < *qtd - 1; i++) {
            lista[i] = lista[i + 1];
        }
        (*qtd)--;
        printf("Aluno excluido!\n");
    }
}

void pesquisarPorRA(Aluno lista[], int qtd) {
    int ra, pos;

    printf("RA: ");
    ra = lerInteiro();

    // a busca binaria so funciona com o array ordenado
    ordenarPorRA(lista, qtd);
    pos = buscaBinaria(lista, qtd, ra);

    if (pos == -1) {
        printf("Aluno nao encontrado!\n");
    } else {
        mostrarCabecalho();
        mostrarAluno(lista[pos]);
    }
}

// Busca linear pelo nome: strstr procura o texto digitado dentro de cada nome
void pesquisarPorNome(Aluno lista[], int qtd) {
    char texto[TAM_NOME];
    int i, achou = 0;

    printf("Nome (ou parte do nome): ");
    lerNome(texto);

    for (i = 0; i < qtd; i++) {
        if (strstr(lista[i].nome, texto) != NULL) {
            if (achou == 0) {
                mostrarCabecalho();
            }
            mostrarAluno(lista[i]);
            achou++;
        }
    }

    if (achou == 0) {
        printf("Nenhum aluno encontrado.\n");
    }
}

void mostrarRanking(Aluno lista[], int qtd) {
    int i;

    if (qtd == 0) {
        printf("Nenhum aluno cadastrado.\n");
        return;
    }

    ordenarPorMedia(lista, qtd);

    printf("\nPOS  NOME                       MEDIA\n");
    for (i = 0; i < qtd; i++) {
        printf("%2do  %-25s %6.2f\n", i + 1, lista[i].nome, lista[i].media);
    }
}

// MATRIZ: cada linha e um aluno e cada coluna e uma nota.
// A media de cada coluna e a media da turma naquela prova.
void calcularMediasDaTurma(Aluno lista[], int qtd, float medias[]) {
    float matriz[MAX_ALUNOS][QTD_NOTAS];
    float soma;
    int i, j;

    for (i = 0; i < qtd; i++) {
        for (j = 0; j < QTD_NOTAS; j++) {
            matriz[i][j] = lista[i].notas[j];
        }
    }

    for (j = 0; j < QTD_NOTAS; j++) {
        soma = 0;
        for (i = 0; i < qtd; i++) {
            soma = soma + matriz[i][j];
        }
        medias[j] = soma / qtd;
    }
}

void boletimTurma(Aluno lista[], int qtd) {
    float medias[QTD_NOTAS];
    int i, j;

    if (qtd == 0) {
        printf("Nenhum aluno cadastrado.\n");
        return;
    }

    printf("\n%-25s %5s %5s %5s\n", "ALUNO", "N1", "N2", "N3");
    for (i = 0; i < qtd; i++) {
        printf("%-25s", lista[i].nome);
        for (j = 0; j < QTD_NOTAS; j++) {
            printf(" %5.1f", lista[i].notas[j]);
        }
        printf("\n");
    }

    calcularMediasDaTurma(lista, qtd, medias);
    printf("%-25s %5.1f %5.1f %5.1f\n", "MEDIA DA TURMA", medias[0], medias[1], medias[2]);
}
