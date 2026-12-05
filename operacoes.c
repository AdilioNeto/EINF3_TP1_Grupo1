#ifndef OPERACOES_C
#define OPERACOES_C

#include <stdlib.h>
#include "operacoes.h"
#include "editor.c"  // Usou-se a extensão .c por questões de desenvolvimento e devido a IDE utilizada

enum operacoes
{
    INSERCAO,
    REMOCAO
};

struct operacao
{
    enum operacoes tipo_operacao; // '0' para inserção, '1' para remoção
    Conteudo *linha_afetada;
    struct operacao *prox;
};

struct historico
{
    struct operacao *topo;
};

Historico *criar_historico()
{

    Historico *historico = (Historico *)malloc(sizeof(Historico));
    if (!historico)
    {
        printf("Erro ao alocar memória para o histórico\n");
        return NULL;
    }
    historico->topo = NULL;
    return historico;
}

Historico *liberar_historico(Historico *historico)
{
    if (!historico)
        return NULL;

    while (historico->topo)
    {
        struct operacao *temp = historico->topo;
        historico->topo = historico->topo->prox;
        free(temp);
    }

    free(historico);
    return NULL;
}

Historico *adicionar_operacao(Historico *historico, TipoOperacao tipo, Conteudo *linha_afetada)
{
    if (!historico)
    {
        printf("Erro: histórico nulo\n");
        return NULL;
    }

    struct operacao *nova_operacao = (struct operacao *)malloc(sizeof(struct operacao));

    if (!nova_operacao)
    {
        printf("Erro ao alocar memória para a nova operação\n");
        return historico;
    }

    nova_operacao->tipo_operacao = tipo;
    nova_operacao->linha_afetada = linha_afetada;
    nova_operacao->prox = historico->topo;
    historico->topo = nova_operacao;

    return historico;
}

Historico *remover_ultima_operacao(Historico *historico)
{
    if (!historico || !historico->topo)
    {
        printf("Erro: histórico vazio ou nulo\n");
        return NULL;
    }

    struct operacao *temp = historico->topo;
    historico->topo = historico->topo->prox;
    free(temp);

    return historico;
}

#endif // OPERACOES_C