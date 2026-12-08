#include <string.h>
#include "ordenacao.h"

// Troca dois alunos de lugar. Usa ponteiros para mudar o array de verdade.
void trocar(Aluno *a, Aluno *b) {
    Aluno aux = *a;
    *a = *b;
    *b = aux;
}

// BUBBLE SORT: compara cada aluno com o vizinho da direita e troca se estiver fora de ordem.
// A cada volta do for de fora, o maior vai para o final do array.
// Por isso o for de dentro vai ate qtd - 1 - i: os ultimos i ja estao no lugar certo.

// RA em ordem crescente (usado antes da busca binaria)
void ordenarPorRA(Aluno lista[], int qtd) {
    int i, j;

    for (i = 0; i < qtd - 1; i++) {
        for (j = 0; j < qtd - 1 - i; j++) {
            if (lista[j].ra > lista[j + 1].ra) {
                trocar(&lista[j], &lista[j + 1]);
            }
        }
    }
}

// Nome em ordem alfabetica (strcmp > 0 significa que o primeiro vem depois)
void ordenarPorNome(Aluno lista[], int qtd) {
    int i, j;

    for (i = 0; i < qtd - 1; i++) {
        for (j = 0; j < qtd - 1 - i; j++) {
            if (strcmp(lista[j].nome, lista[j + 1].nome) > 0) {
                trocar(&lista[j], &lista[j + 1]);
            }
        }
    }
}

// Media da maior para a menor (usado no ranking)
void ordenarPorMedia(Aluno lista[], int qtd) {
    int i, j;

    for (i = 0; i < qtd - 1; i++) {
        for (j = 0; j < qtd - 1 - i; j++) {
            if (lista[j].media < lista[j + 1].media) {
                trocar(&lista[j], &lista[j + 1]);
            }
        }
    }
}
