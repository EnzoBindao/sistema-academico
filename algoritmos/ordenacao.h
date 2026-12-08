#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "../models/aluno.h"

void trocar(Aluno *a, Aluno *b);
void ordenarPorRA(Aluno lista[], int qtd);
void ordenarPorNome(Aluno lista[], int qtd);
void ordenarPorMedia(Aluno lista[], int qtd);

#endif
