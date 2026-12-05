#include <stdio.h>
#include <locale.h>
#include "editor.c"  // Usou-se a extensão .c por questões de desenvolvimento e devido a IDE utilizada
#include "cores.h"

MiniEditor *editor = NULL;

void inserir(int posicao);
void editar();

int main()
{

    setlocale(LC_ALL, ".UTF-8");

    int opcao;

    editor = criar_mini_editor();

    if (!editor)
    {
        printf("Erro ao criar o editor\n");
        return 1;
    }

    do
    {
        system("cls");

        printf(COR_VERDE_CLARO ":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n");
        printf("::                                                                                   ::\n");
        printf("::               " COR_VERMELHO "MINI-EDITOR DE TEXTO (ASV - VERSÃO 1.0) - GRUPO 1" COR_VERDE_CLARO "                   ::\n");
        printf("::                                                                                   ::\n");
        printf(":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n\n" COR_RESET);

        imprimir_conteudo(editor);

        printf(COR_AZUL "\n:: : OPERAÇÕES : ::\n" COR_CINZA_CLARO);
        printf("1. Inserir nova linha antes do cursor\n");
        printf("2. Inserir nova linha depois do cursor\n");
        printf("3. Mover cursor para cima\n");
        printf("4. Mover cursor para baixo\n");
        printf("5. Apagar linha actual\n");
        printf("6. Editar linha actual\n");
        printf("8. Duplicar e trocar linhas adjacentes\n");
        printf("9. Desfazer última operação (undo)\n");
        printf(COR_VERMELHO "0. Sair\n" COR_RESET);

        printf("\nEscolha uma opção: " COR_AZUL);
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            inserir(0);
            break;
        case 2:
            inserir(1);
            break;
        case 3:
            editor = mover_cursor_para_cima(editor);
            break;
        case 4:
            editor = mover_cursor_para_baixo(editor);
            break;
        case 5:
            editor = apagar_linha_actual(editor, 1);
            break;
        case 6:
            editar();
            break;
        case 8:
            editor = duplicar_e_trocar_linhas_adjacentes(editor);
            break;
        case 9:
            editor = desfazer_ultima_operacao(editor);
            break;
        case 0:
            printf(COR_VERMELHO "\nSaindo do editor...\n" COR_RESET);
            break;
        }

    } while (opcao);

    liberar_editor(editor);

    return 0;
}

void inserir(int posicao)
{
    char linha[80];
    printf(COR_PRETO_CLARO "\nDigite a linha a ser inserida: \n" COR_RESET);
    fflush(stdin); // Limpa o buffer de entrada
    scanf(" %[^\n]", linha);

    if (posicao)
        editor = inserir_nova_linha_depois_do_cursor(editor, linha, 1);
    else
        editor = inserir_nova_linha_antes_do_cursor(editor, linha, 1);
}

void editar()
{
    char linha[80];
    printf(COR_PRETO_CLARO "\nDigite a nova linha: \n" COR_RESET);
    fflush(stdin); // Limpa o buffer de entrada
    scanf(" %[^\n]", linha);
    editor = editar_linha_actual(editor, linha);
}
