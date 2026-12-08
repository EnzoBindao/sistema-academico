@echo off
REM Compila o Sistema Academico no Windows (precisa do gcc no PATH)
echo Compilando... (o sqlite3.c e grande, pode levar uns 30 segundos)
gcc main.c models/aluno.c algoritmos/busca.c algoritmos/ordenacao.c persistencia/banco.c comandos/comandos.c sqlite/sqlite3.c -o sistema_academico.exe
if %errorlevel% neq 0 (
    echo Erro na compilacao.
    pause
    exit /b 1
)
echo Compilado com sucesso! Abrindo o programa...
echo.
sistema_academico.exe
pause
