// MODO COMANDO: usado pela interface grafica.
// Exemplo: sistema_academico.exe cadastrar 101 "Ana Souza" 8.5 9 7
// Resposta: um aluno por linha (RA;nome;n1;n2;n3;media;situacao), ou OK;mensagem / ERRO;mensagem
#include <stdio.h>
#include <string.h>
#include "comandos.h"
#include "../algoritmos/busca.h"
#include "../algoritmos/ordenacao.h"
#include "../persistencia/banco.h"

void imprimirLinha(Aluno a) {
    printf("%d;%s;%.2f;%.2f;%.2f;%.2f;%s\n",
           a.ra, a.nome, a.notas[0], a.notas[1], a.notas[2], a.media, situacao(a.media));
}

// Le RA, nome e notas dos argumentos e valida. Retorna 1 se estiver tudo certo.
int montarAluno(char *argv[], Aluno *a) {
    int i;

    if (sscanf(argv[2], "%d", &a->ra) != 1 || a->ra <= 0) {
        printf("ERRO;RA invalido\n");
        return 0;
    }

    if (strlen(argv[3]) == 0 || strlen(argv[3]) >= TAM_NOME ||
        strchr(argv[3], '\'') != NULL || strchr(argv[3], ';') != NULL) {
        printf("ERRO;Nome invalido (nao pode ficar vazio nem ter apostrofo)\n");
        return 0;
    }
    strcpy(a->nome, argv[3]);

    for (i = 0; i < QTD_NOTAS; i++) {
        if (sscanf(argv[4 + i], "%f", &a->notas[i]) != 1 || a->notas[i] < 0 || a->notas[i] > 10) {
            printf("ERRO;Nota %d invalida (use um valor de 0 a 10)\n", i + 1);
            return 0;
        }
    }

    calcularMedia(a);
    return 1;
}

void executarComando(int argc, char *argv[], Aluno lista[], int qtd) {
    char *comando = argv[1];
    Aluno a;
    float medias[QTD_NOTAS];
    int i, pos, ra = 0;

    if (strcmp(comando, "listar") == 0) {
        ordenarPorNome(lista, qtd);
        for (i = 0; i < qtd; i++) {
            imprimirLinha(lista[i]);
        }

    } else if (strcmp(comando, "ranking") == 0) {
        ordenarPorMedia(lista, qtd);
        for (i = 0; i < qtd; i++) {
            imprimirLinha(lista[i]);
        }

    } else if (strcmp(comando, "buscar_ra") == 0 && argc == 3) {
        sscanf(argv[2], "%d", &ra);
        ordenarPorRA(lista, qtd);              // a busca binaria precisa do array ordenado
        pos = buscaBinaria(lista, qtd, ra);
        if (pos == -1) {
            printf("ERRO;Nenhum aluno com o RA %s\n", argv[2]);
        } else {
            imprimirLinha(lista[pos]);
        }

    } else if (strcmp(comando, "buscar_nome") == 0 && argc == 3) {
        for (i = 0; i < qtd; i++) {            // busca linear pelo nome
            if (strstr(lista[i].nome, argv[2]) != NULL) {
                imprimirLinha(lista[i]);
            }
        }

    } else if (strcmp(comando, "boletim") == 0) {
        if (qtd == 0) {
            printf("ERRO;Nenhum aluno cadastrado\n");
        } else {
            calcularMediasDaTurma(lista, qtd, medias);
            printf("OK;Media da turma: N1 = %.2f | N2 = %.2f | N3 = %.2f\n", medias[0], medias[1], medias[2]);
        }

    } else if (strcmp(comando, "cadastrar") == 0 && argc == 7) {
        if (!montarAluno(argv, &a)) return;

        if (qtd == MAX_ALUNOS) {
            printf("ERRO;Limite de alunos atingido\n");
        } else if (buscaLinear(lista, qtd, a.ra) != -1) {
            printf("ERRO;Ja existe um aluno com o RA %d\n", a.ra);
        } else if (inserirNoBanco(a)) {
            printf("OK;Aluno %s cadastrado\n", a.nome);
        }

    } else if (strcmp(comando, "alterar") == 0 && argc == 7) {
        if (!montarAluno(argv, &a)) return;

        if (buscaLinear(lista, qtd, a.ra) == -1) {
            printf("ERRO;Nenhum aluno com o RA %d\n", a.ra);
        } else if (atualizarNoBanco(a)) {
            printf("OK;Aluno %s alterado\n", a.nome);
        }

    } else if (strcmp(comando, "excluir") == 0 && argc == 3) {
        sscanf(argv[2], "%d", &ra);
        pos = buscaLinear(lista, qtd, ra);
        if (pos == -1) {
            printf("ERRO;Nenhum aluno com o RA %s\n", argv[2]);
        } else if (excluirDoBanco(ra)) {
            printf("OK;Aluno %s excluido\n", lista[pos].nome);
        }

    } else {
        printf("ERRO;Comando invalido\n");
    }
}
