#ifndef OPERACOES_H
#define OPERACOES_H

typedef enum operacoes TipoOperacao;
typedef struct operacao Operacao;
typedef struct historico Historico;

Historico *criar_historico();
Historico *liberar_historico(Historico *historico);
Historico *adicionar_operacao(Historico *historico, TipoOperacao tipo, Conteudo *linha_afetada);
Historico *remover_ultima_operacao(Historico *historico);

#endif // OPERACOES_H