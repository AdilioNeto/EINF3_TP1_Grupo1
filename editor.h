#ifndef EDITOR_H
#define EDITOR_H

typedef struct mini_editor MiniEditor;
typedef struct linha Conteudo;

MiniEditor *criar_mini_editor();
MiniEditor *inserir_nova_linha_antes_do_cursor(MiniEditor *editor, char linha[80], int guardar_linha_inserida);
MiniEditor *inserir_nova_linha_depois_do_cursor(MiniEditor *editor, char linha[80], int guardar_linha_inserida);
MiniEditor *mover_cursor_para_cima(MiniEditor *editor);
MiniEditor *mover_cursor_para_baixo(MiniEditor *editor);
MiniEditor *apagar_linha_actual(MiniEditor *editor, int guardar_linha_apagada);
MiniEditor *editar_linha_actual(MiniEditor *editor, char linha[80]);
MiniEditor *duplicar_e_trocar_linhas_adjacentes(MiniEditor *editor);
MiniEditor *desfazer_ultima_operacao(MiniEditor *editor); // undo

// Funções auxilizares:
void imprimir_conteudo(MiniEditor *editor);
void liberar_editor(MiniEditor *editor);

#endif // EDITOR_H
