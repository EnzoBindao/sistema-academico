#ifndef BANCO_H
#define BANCO_H

#include "../models/aluno.h"

int abrirBanco();
void fecharBanco();
void carregarDoBanco(Aluno lista[], int *qtd);
int inserirNoBanco(Aluno a);
int atualizarNoBanco(Aluno a);
int excluirDoBanco(int ra);

#endif
