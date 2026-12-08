#ifndef COMANDOS_H
#define COMANDOS_H

#include "../models/aluno.h"

// Executa um comando recebido pela linha de comando (usado pela interface grafica)
void executarComando(int argc, char *argv[], Aluno lista[], int qtd);

#endif
