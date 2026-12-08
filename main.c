// SISTEMA ACADEMICO - Projeto Integrador - Algoritmos e Programacao II - 2026
#include <stdio.h>
#include "models/aluno.h"
#include "persistencia/banco.h"
#include "comandos/comandos.h"

void mostrarMenu() {
    printf("\n===== SISTEMA ACADEMICO =====\n");
    printf("1 - Cadastrar aluno\n");
    printf("2 - Listar alunos\n");
    printf("3 - Alterar nome\n");
    printf("4 - Alterar notas\n");
    printf("5 - Excluir aluno\n");
    printf("6 - Pesquisar por RA\n");
    printf("7 - Pesquisar por nome\n");
    printf("8 - Ranking da turma\n");
    printf("9 - Boletim da turma\n");
    printf("0 - Sair\n");
    printf("Opcao: ");
}

// argc = quantidade de argumentos, argv = os argumentos digitados depois do nome do programa
int main(int argc, char *argv[]) {
    Aluno alunos[MAX_ALUNOS];   // array de structs com todos os alunos
    int qtd = 0;                // quantos alunos estao cadastrados
    int opcao;

    if (!abrirBanco()) {
        return 1;
    }

    // recupera os alunos salvos nas execucoes anteriores
    carregarDoBanco(alunos, &qtd);

    // Com um comando (vindo da interface grafica), executa so ele e termina
    if (argc > 1) {
        executarComando(argc, argv, alunos, qtd);
        fecharBanco();
        return 0;
    }

    printf("%d aluno(s) carregado(s) do banco.\n", qtd);

    do {
        mostrarMenu();
        opcao = lerInteiro();

        switch (opcao) {
            case 1: cadastrarAluno(alunos, &qtd); break;
            case 2: listarAlunos(alunos, qtd); break;
            case 3: alterarNome(alunos, qtd); break;
            case 4: alterarNotas(alunos, qtd); break;
            case 5: excluirAluno(alunos, &qtd); break;
            case 6: pesquisarPorRA(alunos, qtd); break;
            case 7: pesquisarPorNome(alunos, qtd); break;
            case 8: mostrarRanking(alunos, qtd); break;
            case 9: boletimTurma(alunos, qtd); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    fecharBanco();
    return 0;
}
