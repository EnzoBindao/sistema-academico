-- O programa em C ja cria esta tabela sozinho ao abrir (funcao abrirBanco).
-- Este script serve para criar o banco manualmente: sqlite3 alunos.db < banco/criar_tabelas.sql

-- A media nao e guardada: o programa calcula a partir das 3 notas
CREATE TABLE IF NOT EXISTS alunos (
    ra    INTEGER PRIMARY KEY,   -- PRIMARY KEY: o banco nao deixa repetir o RA
    nome  TEXT    NOT NULL,
    nota1 REAL    NOT NULL,
    nota2 REAL    NOT NULL,
    nota3 REAL    NOT NULL
);

-- Alunos de exemplo (os mesmos que ja estao no alunos.db)
INSERT OR IGNORE INTO alunos VALUES (20260001, 'Ana Souza',          8.5, 9.0, 7.5);
INSERT OR IGNORE INTO alunos VALUES (20260002, 'Bruno Lima Santos',  6.0, 6.0, 7.0);
INSERT OR IGNORE INTO alunos VALUES (20260003, 'Carla Mendes',       3.0, 2.5, 4.0);
INSERT OR IGNORE INTO alunos VALUES (20260004, 'Daniel Rocha',       7.0, 6.0, 6.5);
INSERT OR IGNORE INTO alunos VALUES (20260005, 'Eduarda Alves',     10.0, 9.5, 9.0);
