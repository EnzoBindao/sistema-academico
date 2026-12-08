# Sistema Acadêmico em C + SQLite

Sistema para controlar os alunos de uma turma: cadastra RA, nome e 3 notas, calcula a média e a situação de cada aluno, faz pesquisas e gera ranking e boletim. Os dados ficam salvos num banco **SQLite**, e o sistema pode ser usado de dois jeitos: pelo **menu no console (C)** ou por uma **interface gráfica em Python/Tkinter** que chama o programa em C.

> Projeto Integrador da disciplina **Algoritmos e Programação II**, Engenharia da Computação, Universidade Presbiteriana Mackenzie, 2º semestre de 2026. Desenvolvido em grupo de 5 alunos.

<!-- Para mostrar prints, salve as imagens na pasta docs/ e apague esta linha e a de baixo:
![Interface gráfica](docs/interface.png)
-->

## Tecnologias

`C` · `SQLite (API em C)` · `SQL` · `Python` · `Tkinter` · `gcc`

## Funcionalidades

| Opção | O que faz | Conceito usado |
|---|---|---|
| 1 | Cadastrar aluno | struct, validação, busca linear (RA repetido), `INSERT` |
| 2 | Listar em ordem alfabética | Bubble Sort por nome |
| 3 | Alterar nome | busca linear, `UPDATE` |
| 4 | Alterar notas e recalcular a média | ponteiros, `UPDATE` |
| 5 | Excluir aluno | busca linear, `DELETE` |
| 6 | Pesquisar por RA | Bubble Sort por RA + **busca binária** |
| 7 | Pesquisar por nome | **busca linear** |
| 8 | Ranking da turma | Bubble Sort por média |
| 9 | Boletim da turma | **matriz** de notas |

**Situação do aluno:** média ≥ 6 → Aprovado · média ≥ 4 → Recuperação · abaixo de 4 → Reprovado.

**Validações:** opção inválida no menu, nota fora de 0 a 10, RA repetido, RA inexistente, nome vazio e confirmação antes de excluir.

## Como rodar

**Requisitos:** `gcc` (no Windows, MinGW ou MSYS2) e, para a interface, **Python 3**. Não precisa instalar o SQLite: o código dele já está na pasta `sqlite/`.

**Windows**
```bash
gcc main.c models/aluno.c algoritmos/busca.c algoritmos/ordenacao.c persistencia/banco.c comandos/comandos.c sqlite/sqlite3.c -o sistema_academico.exe
.\sistema_academico.exe
```
Ou dê dois cliques em `compilar.bat`. A primeira compilação leva uns 30 segundos por causa do SQLite.

**Linux**
```bash
gcc main.c models/aluno.c algoritmos/busca.c algoritmos/ordenacao.c persistencia/banco.c comandos/comandos.c sqlite/sqlite3.c -o sistema_academico -lpthread -ldl -lm
./sistema_academico
```

**Interface gráfica** (depois de compilar)
```bash
py interface/interface.py
```
Ou dê dois cliques em `abrir_interface.bat`.

O banco `alunos.db` é criado sozinho na primeira execução. Para carregar 5 alunos de exemplo (dados fictícios): `sqlite3 alunos.db < banco/criar_tabelas.sql`.

## Estrutura do projeto

```
├── main.c                      -> menu e escolha entre console e modo comando
├── models/aluno.h / aluno.c    -> struct Aluno, leitura de dados e opções do menu
├── algoritmos/busca.*          -> busca linear e busca binária
├── algoritmos/ordenacao.*      -> Bubble Sort por RA, nome e média
├── persistencia/banco.*        -> acesso ao SQLite (INSERT, UPDATE, DELETE, SELECT)
├── comandos/comandos.*         -> modo comando usado pela interface
├── interface/interface.py      -> janela em Python + Tkinter
├── banco/criar_tabelas.sql     -> script da tabela + dados de exemplo
└── sqlite/                     -> SQLite amalgamation (biblioteca de domínio público)
```

## Como funciona

**Banco de dados.** Tabela `alunos (ra INTEGER PRIMARY KEY, nome TEXT, nota1 REAL, nota2 REAL, nota3 REAL)`. Quando o programa abre, carrega todos os alunos para um array de structs; cada cadastro, alteração ou exclusão é gravado na hora. A média não fica no banco: é calculada em C. Busca e ordenação também são feitas em C, que era o objetivo da disciplina.

**Interface + C.** A interface não tem regra de negócio. Cada botão roda o programa em C com um comando (usando `argc`/`argv`), e o C responde em texto:

```
> .\sistema_academico.exe cadastrar 101 "Ana Souza" 8.5 9 7
OK;Aluno Ana Souza cadastrado
> .\sistema_academico.exe cadastrar 101 "Outro" 5 5 5
ERRO;Ja existe um aluno com o RA 101
> .\sistema_academico.exe listar
101;Ana Souza;8.50;9.00;7.00;8.17;Aprovado
```

| Comando | O que o C faz |
|---|---|
| `listar` / `ranking` | Bubble Sort por nome / por média |
| `buscar_ra RA` | Bubble Sort por RA + busca binária |
| `buscar_nome texto` | busca linear |
| `boletim` | matriz de notas, média de cada prova |
| `cadastrar` / `alterar` / `excluir` | valida, faz busca linear e grava no banco |

## Limitações conhecidas

- O SQL é montado com `sprintf` e executado com `sqlite3_exec`. Por isso o programa recusa nomes com apóstrofo. O correto seria usar *prepared statements* (`sqlite3_prepare_v2` + `sqlite3_bind_*`), que também protegem contra **SQL injection**. É a próxima melhoria planejada.
- Os alunos ficam num array fixo de 100 posições.
- O Bubble Sort foi usado por ser conteúdo da disciplina; para muitos dados, `qsort` seria mais eficiente.

## Equipe e minha participação

**Equipe:** Enzo Bindão · Felipe Carvalho · Afonso Quintale · Lucas Veiga · Felipe Costa

O código foi dividido em partes entre os integrantes. A minha parte foi a **estrutura inicial do projeto, a `struct Aluno` e o menu do console** (`main.c` e `models/aluno.h`). Também estudei o projeto inteiro para a apresentação ao professor, em que cada integrante explicou o código e respondeu perguntas.

## O que aprendi

- Dividir um programa em C em módulos (`.h` / `.c`) e compilar tudo junto.
- Usar a API do SQLite em C para guardar dados de forma permanente.
- Implementar busca linear e binária, e entender por que a binária exige o array ordenado.
- Integrar duas linguagens: Python cuidando só da tela e C cuidando da lógica, conversando pela linha de comando.

## Uso de inteligência artificial

Este projeto foi desenvolvido **com a ajuda do Claude, assistente de IA da Anthropic**. A IA foi usada para ajudar a escrever e organizar o código, explicar conceitos e montar a documentação. O grupo revisou, testou e estudou todo o código, e apresentou e defendeu o projeto ao professor.
