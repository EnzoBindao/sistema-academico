#include <stdio.h>
#include <string.h>
#include "../sqlite/sqlite3.h"
#include "banco.h"

// Ponteiro para a conexao com o banco. static: so este arquivo enxerga.
static sqlite3 *db;

// sqlite3_exec roda um comando SQL que nao devolve dados (CREATE, INSERT, UPDATE, DELETE)
static int executarSQL(char sql[]) {
    char *erro = NULL;

    if (sqlite3_exec(db, sql, NULL, NULL, &erro) != SQLITE_OK) {
        printf("Erro no banco: %s\n", erro);
        sqlite3_free(erro);
        return 0;
    }
    return 1;
}

// sqlite3_open abre o arquivo alunos.db (se ele nao existir, o SQLite cria)
int abrirBanco() {
    if (sqlite3_open("alunos.db", &db) != SQLITE_OK) {
        printf("Erro ao abrir o banco: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    // IF NOT EXISTS: a tabela so e criada na primeira vez
    return executarSQL("CREATE TABLE IF NOT EXISTS alunos ("
                       "ra INTEGER PRIMARY KEY, "
                       "nome TEXT NOT NULL, "
                       "nota1 REAL NOT NULL, "
                       "nota2 REAL NOT NULL, "
                       "nota3 REAL NOT NULL);");
}

void fecharBanco() {
    sqlite3_close(db);
}

// SELECT: quando o programa abre, traz todos os alunos do banco para o array.
// E isso que faz os dados continuarem depois que o programa e fechado.
void carregarDoBanco(Aluno lista[], int *qtd) {
    sqlite3_stmt *consulta;

    *qtd = 0;
    sqlite3_prepare_v2(db, "SELECT ra, nome, nota1, nota2, nota3 FROM alunos;", -1, &consulta, NULL);

    // cada sqlite3_step devolve uma linha da tabela; sqlite3_column_... le cada coluna (0 = ra, 1 = nome...)
    while (sqlite3_step(consulta) == SQLITE_ROW && *qtd < MAX_ALUNOS) {
        lista[*qtd].ra = sqlite3_column_int(consulta, 0);
        strncpy(lista[*qtd].nome, (char *) sqlite3_column_text(consulta, 1), TAM_NOME - 1);
        lista[*qtd].nome[TAM_NOME - 1] = '\0';
        lista[*qtd].notas[0] = sqlite3_column_double(consulta, 2);
        lista[*qtd].notas[1] = sqlite3_column_double(consulta, 3);
        lista[*qtd].notas[2] = sqlite3_column_double(consulta, 4);
        calcularMedia(&lista[*qtd]);
        (*qtd)++;
    }

    sqlite3_finalize(consulta);   // libera a consulta da memoria
}

// sprintf monta o comando SQL com os dados do aluno, como um printf que escreve numa string
int inserirNoBanco(Aluno a) {
    char sql[300];

    sprintf(sql, "INSERT INTO alunos VALUES (%d, '%s', %.2f, %.2f, %.2f);",
            a.ra, a.nome, a.notas[0], a.notas[1], a.notas[2]);
    return executarSQL(sql);
}

int atualizarNoBanco(Aluno a) {
    char sql[300];

    sprintf(sql, "UPDATE alunos SET nome = '%s', nota1 = %.2f, nota2 = %.2f, nota3 = %.2f WHERE ra = %d;",
            a.nome, a.notas[0], a.notas[1], a.notas[2], a.ra);
    return executarSQL(sql);
}

int excluirDoBanco(int ra) {
    char sql[100];

    sprintf(sql, "DELETE FROM alunos WHERE ra = %d;", ra);
    return executarSQL(sql);
}
