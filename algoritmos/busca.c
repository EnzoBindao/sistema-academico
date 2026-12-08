#include "busca.h"

// BUSCA LINEAR: olha um aluno de cada vez, do primeiro ao ultimo.
// Retorna a posicao do aluno no array ou -1 se nao encontrar.
int buscaLinear(Aluno lista[], int qtd, int ra) {
    int i;

    for (i = 0; i < qtd; i++) {
        if (lista[i].ra == ra) {
            return i;
        }
    }
    return -1;
}

// BUSCA BINARIA: olha o aluno do meio e descarta metade do array a cada passo.
// O array PRECISA estar ordenado por RA.
int buscaBinaria(Aluno lista[], int qtd, int ra) {
    int inicio = 0;
    int fim = qtd - 1;
    int meio;

    while (inicio <= fim) {
        meio = (inicio + fim) / 2;

        if (lista[meio].ra == ra) {
            return meio;
        } else if (ra < lista[meio].ra) {
            fim = meio - 1;         // procura na metade da esquerda
        } else {
            inicio = meio + 1;      // procura na metade da direita
        }
    }
    return -1;
}
