# Interface grafica: so desenha a janela e chama o programa em C, que faz todo o trabalho
# (validacao, busca, ordenacao e banco). A resposta do C vem em linhas separadas por ";".
import os
import subprocess
import tkinter as tk
from tkinter import ttk, messagebox

# Pasta do projeto (uma acima desta) e caminho do programa em C
PASTA_PROJETO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROGRAMA_C = os.path.join(PASTA_PROJETO, "sistema_academico.exe")


# Comunicando com o sistema em C:

def executar_c(*argumentos):
    """Roda o programa em C com um comando e devolve as linhas que ele imprimiu."""
    resultado = subprocess.run(
        [PROGRAMA_C, *argumentos],
        cwd=PASTA_PROJETO,         # roda na pasta do projeto, onde esta o alunos.db
        capture_output=True,       # guarda o que o programa em C imprimiu
        text=True,
        encoding="mbcs",           # mesma codificacao do Windows usada pelo C (acentos)
        creationflags=subprocess.CREATE_NO_WINDOW,
    )
    return resultado.stdout.strip().splitlines()


def resposta_ok(linhas):
    """Mostra a mensagem OK/ERRO do programa em C. Retorna True se deu certo."""
    if not linhas:
        messagebox.showerror("Erro", "O programa em C nao respondeu.")
        return False

    ultima = linhas[-1]
    if ultima.startswith("OK;"):
        barra_status.config(text=ultima[3:], fg="#1B5E20")
        return True

    messagebox.showerror("Erro", ultima.replace("ERRO;", ""))
    return False


# Tabela:

def mostrar_na_tabela(linhas, titulo):
    """Apaga a tabela e coloca nela os alunos que o programa em C devolveu."""
    tabela.delete(*tabela.get_children())
    quantidade = 0

    for linha in linhas:
        if linha.startswith("ERRO;"):
            barra_status.config(text=linha[5:], fg="#B71C1C")
            return

        # RA;nome;n1;n2;n3;media;situacao  (rsplit protege nomes com espacos)
        ra, resto = linha.split(";", 1)
        nome, n1, n2, n3, media, situacao = resto.rsplit(";", 5)
        tabela.insert("", "end", values=(ra, nome, n1, n2, n3, media, situacao), tags=(situacao,))
        quantidade += 1

    barra_status.config(text=f"{titulo}: {quantidade} aluno(s)", fg="#37474F")


# Acao dos botoes:

def ler_formulario():
    """Pega o que foi digitado. Troca virgula por ponto nas notas (7,5 -> 7.5)."""
    notas = [campo.get().strip().replace(",", ".") for campo in campos_notas]
    return [campo_ra.get().strip(), campo_nome.get().strip(), *notas]


def limpar_formulario():
    campo_ra.config(state="normal")
    for campo in [campo_ra, campo_nome, *campos_notas]:
        campo.delete(0, tk.END)
    campo_ra.focus()


def listar():
    mostrar_na_tabela(executar_c("listar"), "Alunos em ordem alfabética")


def ranking():
    mostrar_na_tabela(executar_c("ranking"), "Ranking por média")


def atualizar_depois_de_salvar(linhas):
    """Limpa o formulario, recarrega a tabela e mostra a mensagem do programa em C."""
    limpar_formulario()
    listar()
    barra_status.config(text=linhas[-1][3:], fg="#1B5E20")


def cadastrar():
    linhas = executar_c("cadastrar", *ler_formulario())
    if resposta_ok(linhas):
        atualizar_depois_de_salvar(linhas)


def alterar():
    linhas = executar_c("alterar", *ler_formulario())
    if resposta_ok(linhas):
        atualizar_depois_de_salvar(linhas)


def excluir():
    ra = campo_ra.get().strip()
    if ra == "":
        messagebox.showwarning("Excluir", "Selecione um aluno na tabela ou digite o RA.")
        return
    if messagebox.askyesno("Excluir", f"Excluir o aluno de RA {ra}?"):
        linhas = executar_c("excluir", ra)
        if resposta_ok(linhas):
            atualizar_depois_de_salvar(linhas)


def buscar_por_ra():
    mostrar_na_tabela(executar_c("buscar_ra", campo_busca.get().strip()), "Busca binária por RA")


def buscar_por_nome():
    mostrar_na_tabela(executar_c("buscar_nome", campo_busca.get().strip()), "Busca linear por nome")


def boletim():
    linhas = executar_c("boletim")
    if resposta_ok(linhas):
        messagebox.showinfo("Boletim da turma", linhas[-1][3:])


def ao_clicar_na_tabela(evento):
    """Quando clica num aluno da tabela, copia os dados dele para o formulario."""
    selecionado = tabela.selection()
    if not selecionado:
        return
    ra, nome, n1, n2, n3, media, situacao = tabela.item(selecionado[0], "values")
    limpar_formulario()
    campo_ra.insert(0, ra)
    campo_nome.insert(0, nome)
    for campo, nota in zip(campos_notas, [n1, n2, n3]):
        campo.insert(0, nota)


# Janela:

janela = tk.Tk()
janela.title("Sistema Acadêmico")
janela.geometry("980x620")
janela.configure(bg="#ECEFF1")

estilo = ttk.Style()
estilo.theme_use("clam")
estilo.configure("Treeview", rowheight=28, font=("Segoe UI", 10))
estilo.configure("Treeview.Heading", font=("Segoe UI", 10, "bold"))

cabecalho = tk.Frame(janela, bg="#14213D")
cabecalho.pack(fill="x")
tk.Label(cabecalho, text="Sistema Acadêmico", bg="#14213D", fg="white",
         font=("Segoe UI", 18, "bold")).pack(side="left", padx=20, pady=12)
tk.Label(cabecalho, text="Algoritmos e Programação II · 2026", bg="#14213D", fg="#F4A261",
         font=("Segoe UI", 10)).pack(side="right", padx=20)

corpo = tk.Frame(janela, bg="#ECEFF1")
corpo.pack(fill="both", expand=True, padx=16, pady=12)

# Lado esquerdo: formulario
formulario = tk.LabelFrame(corpo, text=" Dados do aluno ", bg="white", font=("Segoe UI", 10, "bold"), padx=12, pady=10)
formulario.pack(side="left", fill="y", padx=(0, 12))

def criar_campo(texto, linha, largura=28):
    tk.Label(formulario, text=texto, bg="white", font=("Segoe UI", 10)).grid(row=linha, column=0, sticky="w", pady=4)
    campo = tk.Entry(formulario, width=largura, font=("Segoe UI", 10))
    campo.grid(row=linha, column=1, sticky="w", pady=4)
    return campo

campo_ra = criar_campo("RA", 0)
campo_nome = criar_campo("Nome", 1)
campos_notas = [criar_campo(f"Nota {i}", i + 1, 8) for i in range(1, 4)]

botoes_form = tk.Frame(formulario, bg="white")
botoes_form.grid(row=5, column=0, columnspan=2, pady=(14, 0))

def criar_botao(pai, texto, comando, cor):
    return tk.Button(pai, text=texto, command=comando, bg=cor, fg="white", font=("Segoe UI", 10, "bold"),
                     relief="flat", width=12, cursor="hand2", activebackground="#263238", activeforeground="white")

criar_botao(botoes_form, "Cadastrar", cadastrar, "#2E7D32").grid(row=0, column=0, padx=3, pady=3)
criar_botao(botoes_form, "Alterar", alterar, "#1565C0").grid(row=0, column=1, padx=3, pady=3)
criar_botao(botoes_form, "Excluir", excluir, "#C62828").grid(row=1, column=0, padx=3, pady=3)
criar_botao(botoes_form, "Limpar", limpar_formulario, "#546E7A").grid(row=1, column=1, padx=3, pady=3)

tk.Label(formulario, text="Clique num aluno da tabela\npara alterar ou excluir.", bg="white",
         fg="#607D8B", font=("Segoe UI", 9)).grid(row=6, column=0, columnspan=2, pady=(12, 0))

# Lado direito: pesquisa, botoes de consulta e tabela
direita = tk.Frame(corpo, bg="#ECEFF1")
direita.pack(side="left", fill="both", expand=True)

barra_busca = tk.Frame(direita, bg="#ECEFF1")
barra_busca.pack(fill="x", pady=(0, 8))
tk.Label(barra_busca, text="Pesquisar:", bg="#ECEFF1", font=("Segoe UI", 10)).pack(side="left")
campo_busca = tk.Entry(barra_busca, width=22, font=("Segoe UI", 10))
campo_busca.pack(side="left", padx=6)
criar_botao(barra_busca, "Por RA", buscar_por_ra, "#455A64").pack(side="left", padx=3)
criar_botao(barra_busca, "Por nome", buscar_por_nome, "#455A64").pack(side="left", padx=3)

barra_consultas = tk.Frame(direita, bg="#ECEFF1")
barra_consultas.pack(fill="x", pady=(0, 8))
criar_botao(barra_consultas, "Listar (A-Z)", listar, "#14213D").pack(side="left", padx=(0, 3))
criar_botao(barra_consultas, "Ranking", ranking, "#14213D").pack(side="left", padx=3)
criar_botao(barra_consultas, "Boletim", boletim, "#14213D").pack(side="left", padx=3)

colunas = ("RA", "Nome", "N1", "N2", "N3", "Média", "Situação")
tabela = ttk.Treeview(direita, columns=colunas, show="headings")
larguras = [90, 220, 55, 55, 55, 65, 110]
for coluna, largura in zip(colunas, larguras):
    tabela.heading(coluna, text=coluna)
    tabela.column(coluna, width=largura, anchor="w" if coluna == "Nome" else "center")
tabela.pack(fill="both", expand=True)
tabela.bind("<<TreeviewSelect>>", ao_clicar_na_tabela)

# Cores de fundo de cada situacao
tabela.tag_configure("Aprovado", background="#E8F5E9")
tabela.tag_configure("Recuperacao", background="#FFF8E1")
tabela.tag_configure("Reprovado", background="#FFEBEE")

# Barra de mensagens no rodape
barra_status = tk.Label(janela, text="", anchor="w", bg="#CFD8DC", font=("Segoe UI", 10), padx=12, pady=6)
barra_status.pack(fill="x", side="bottom")

# Ao abrir: confere se o programa em C foi compilado e mostra os alunos
if not os.path.exists(PROGRAMA_C):
    messagebox.showerror("Erro", "Compile o programa em C primeiro (sistema_academico.exe nao encontrado).")
    janela.destroy()
else:
    listar()
    janela.mainloop()
