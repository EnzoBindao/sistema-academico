@echo off
REM Abre a interface grafica (Python). O programa em C precisa estar compilado.
cd /d "%~dp0"
if not exist sistema_academico.exe (
    echo Compile o programa em C primeiro (compilar.bat ou Run Code no VS Code).
    pause
    exit /b 1
)
py interface\interface.py
