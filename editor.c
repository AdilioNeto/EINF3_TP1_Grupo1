#ifndef EDITOR_C
#define EDITOR_C

#include <stdio.h>
#include <stdlib.h>
#include "editor.h"
#include "string.h"
#include "operacoes.c" // Usou-se a extensão .c a por questões de desenvolvimento e devido a IDE utilizada  
#include "cores.h"

struct linha
{
    char data[80];
    struct linha *prox;
    struct linha *ant;
};

struct mini_editor
{
    struct linha *posicao_do_cursor;
    struct linha *conteudo;

    int numero_linhas;

    struct historico *historico; // Ponteiro para o histórico de operações
};

MiniEditor *criar_mini_editor()
{
    MiniEditor *mini_editor = (MiniEditor *)malloc(sizeof(MiniEditor));
    if (!mini_editor)
    {
        printf("Erro ao alocar memória para o editor\n");
        return NULL;
    }
    mini_editor->posicao_do_cursor = NULL;
    mini_editor->conteudo = NULL;
    mini_editor->numero_linhas = 0;
    mini_editor->historico = criar_historico();

    return mini_editor;
}

MiniEditor *inserir_nova_linha_antes_do_cursor(MiniEditor *editor, char linha[80], int guardar_linha_inserida)
{

    if (!editor)
    {
        printf("Erro: editor nulo\n");
        return NULL;
    }

    Conteudo *nova_linha = (Conteudo *)malloc(sizeof(Conteudo));

    if (!nova_linha)
    {
        printf("Erro ao alocar memória para a nova linha\n");
        return editor;
    }

    strcpy(nova_linha->data, linha);
    nova_linha->prox = NULL;
    nova_linha->ant = NULL;
    editor->numero_linhas++;

    if (!editor->conteudo)
    {
        editor->conteudo = nova_linha;
    }

    if (editor->posicao_do_cursor)
    {
        nova_linha->prox = editor->posicao_do_cursor;
        nova_linha->ant = editor->posicao_do_cursor->ant;

        if (editor->posicao_do_cursor->ant)
        {
            editor->posicao_do_cursor->ant->prox = nova_linha;
        }
        else
        {
            editor->conteudo = nova_linha;
        }

        editor->posicao_do_cursor->ant = nova_linha;
    }

    editor->posicao_do_cursor = nova_linha;

    if (guardar_linha_inserida)
        editor->historico = adicionar_operacao(editor->historico, INSERCAO, nova_linha);

    return editor;
}

MiniEditor *inserir_nova_linha_depois_do_cursor(MiniEditor *editor, char linha[80], int guardar_linha_inserida)
{

    if (!editor)
    {
        printf("Erro: editor nulo\n");
        return NULL;
    }

    Conteudo *nova_linha = (Conteudo *)malloc(sizeof(Conteudo));

    if (!nova_linha)
    {
        printf("Erro ao alocar memória para a nova linha\n");
        return editor;
    }

    strcpy(nova_linha->data, linha);
    nova_linha->prox = NULL;
    nova_linha->ant = NULL;
    editor->numero_linhas++;

    if (!editor->conteudo)
    {
        editor->conteudo = nova_linha;
    }

    if (editor->posicao_do_cursor)
    {
        nova_linha->ant = editor->posicao_do_cursor;
        nova_linha->prox = editor->posicao_do_cursor->prox;

        if (editor->posicao_do_cursor->prox)
        {
            editor->posicao_do_cursor->prox->ant = nova_linha;
        }

        editor->posicao_do_cursor->prox = nova_linha;
    }

    editor->posicao_do_cursor = nova_linha;

    if (guardar_linha_inserida)
        editor->historico = adicionar_operacao(editor->historico, INSERCAO, nova_linha);

    return editor;
}

MiniEditor *mover_cursor_para_cima(MiniEditor *editor)
{

    if (!editor)
    {
        printf("Erro: editor nulo\n");
        return NULL;
    }

    if (!editor->posicao_do_cursor)
    {
        printf("Erro: conteúdo nulo\n");
        return editor;
    }

    if (editor->posicao_do_cursor->ant)
    {
        editor->posicao_do_cursor = editor->posicao_do_cursor->ant;
    }

    return editor;
}

MiniEditor *mover_cursor_para_baixo(MiniEditor *editor)
{

    if (!editor)
    {
        printf("Erro: editor nulo\n");
        return NULL;
    }

    if (!editor->posicao_do_cursor)
    {
        printf("Erro: conteúdo nulo\n");
        return editor;
    }

    if (editor->posicao_do_cursor->prox)
    {
        editor->posicao_do_cursor = editor->posicao_do_cursor->prox;
    }

    return editor;
}

MiniEditor *apagar_linha_actual(MiniEditor *editor, int guardar_linha_apagada)
{

    if (!editor)
    {
        printf("Erro: editor nulo\n");
        return NULL;
    }

    if (!editor->posicao_do_cursor)
    {
        printf("Erro: conteúdo nulo\n");
        return editor;
    }

    Conteudo *actual = editor->posicao_do_cursor;

    if (actual->ant)
    {
        actual->ant->prox = actual->prox;
        editor->posicao_do_cursor = actual->ant;
    }
    else
    {
        editor->conteudo = actual->prox;
        editor->posicao_do_cursor = editor->conteudo;
    }

    if (actual->prox)
    {
        actual->prox->ant = actual->ant;
    }

    if (guardar_linha_apagada)
    {
        editor->historico = adicionar_operacao(editor->historico, REMOCAO, actual);
    }
    else
    {
        free(actual);
    }

    editor->numero_linhas--;

    return editor;
}

MiniEditor *editar_linha_actual(MiniEditor *editor, char linha[80])
{

    if (!editor)
    {
        printf("Erro: editor nulo\n");
        return NULL;
    }

    Conteudo *linha_actual = editor->posicao_do_cursor;

    if (!linha_actual)
    {
        linha_actual = (Conteudo *)malloc(sizeof(Conteudo));

        if (!linha_actual)
        {
            printf("Erro: falha na alocação de memória\n");
            return editor;
        }

        linha_actual->prox = NULL;
        linha_actual->ant = NULL;
        editor->posicao_do_cursor = linha_actual;
    }

    strcpy(linha_actual->data, linha);

    return editor;
}

MiniEditor *duplicar_e_trocar_linhas_adjacentes(MiniEditor *editor)
{
    if (!editor)
    {
        printf("Erro: editor nulo\n");
        return NULL;
    }

    if (!editor->conteudo)
    {
        printf("Erro: conteúdo nulo\n");
        return editor;
    }

    if (!editor->numero_linhas || editor->numero_linhas < 2)
    {
        printf("Erro: não há linhas suficientes para duplicar e trocar\n");
        return editor;
    }

    char temp1[80], temp2[80];

    if (editor->posicao_do_cursor && editor->posicao_do_cursor->prox) // de preferência, se houver uma linha depois do cursor, duplicar essa linha
    {
        strcpy(temp1, editor->posicao_do_cursor->data);
        strcpy(temp2, editor->posicao_do_cursor->prox->data);
        mover_cursor_para_baixo(editor);
    }
    else if (editor->posicao_do_cursor && editor->posicao_do_cursor->ant)
    {
        strcpy(temp1, editor->posicao_do_cursor->ant->data);
        strcpy(temp2, editor->posicao_do_cursor->data);
    }

    editor = inserir_nova_linha_depois_do_cursor(editor, temp2, 1);
    editor = inserir_nova_linha_depois_do_cursor(editor, temp1, 1);

    return editor;
}

MiniEditor *desfazer_ultima_operacao(MiniEditor *editor)
{
    if (editor == NULL)
    {
        printf("Erro: editor nulo\n");
        return NULL;
    }

    if (!editor->historico || !editor->historico->topo)
    {
        printf("Erro: histórico vazio\n");
        return editor;
    }

    Operacao *ultima_operacao = editor->historico->topo;

    /* Desfazer uma inserção */
    if (ultima_operacao->tipo_operacao == INSERCAO)
    {
        Conteudo *linha = ultima_operacao->linha_afetada;

        editor->posicao_do_cursor = linha;

        editor = apagar_linha_actual(editor, 0);
    }
    else if (ultima_operacao->tipo_operacao == REMOCAO)
    {
        Conteudo *linha = ultima_operacao->linha_afetada;

        if (!linha->ant)
        {
            Conteudo *aux = editor->conteudo;

            while (aux != NULL && aux != linha->ant)
            {
                aux = aux->prox;
            }
        }

        editor->posicao_do_cursor = linha->ant;

        editor = inserir_nova_linha_depois_do_cursor(editor, linha->data, 0);
    }

    editor->historico = remover_ultima_operacao(editor->historico);

    return editor;
}

// Funções auxilizares:

void imprimir_conteudo(MiniEditor *editor)
{

    printf(COR_PRETO_CLARO ":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n");
    printf("::                                                                                   ::\n");

    if (!editor || !editor->conteudo)
    {
        printf(":: " COR_AZUL_CLARO "%-80s" COR_PRETO_CLARO "  ::\n", ">");
    }
    else
    {
        Conteudo *actual = editor->conteudo;

        while (actual)
        {
            if (actual == editor->posicao_do_cursor)
            {

                printf("::" COR_AZUL_CLARO "> ");
            }
            else
            {
                printf("::  " COR_PRETO_CLARO);
            }
            printf(COR_BRANCO "%-80s" COR_PRETO_CLARO " ::\n", actual->data);
            actual = actual->prox;
        }
    }

    printf("::                                                                                   ::\n");
    printf(":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n");
    printf("  %d %s"
           "    \n",
           editor->numero_linhas, editor->numero_linhas == 1 ? "linha" : "linhas");
    printf(":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n\n" COR_RESET);
}

void liberar_editor(MiniEditor *editor)
{

    if (!editor)
    {
        printf("Erro: editor nulo\n");
        return;
    }

    Conteudo *actual = editor->conteudo;

    while (actual)
    {
        Conteudo *proximo = actual->prox;
        free(actual);
        actual = proximo;
    }

    liberar_historico(editor->historico);

    free(editor);
}

#endif // EDITOR_C