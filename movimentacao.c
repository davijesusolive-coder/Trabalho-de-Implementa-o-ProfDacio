#include <stdio.h>
#include <string.h>
#include "movimentacao.h"
/*
 * TODO (Pessoa 4): implementar de verdade.
 * Deve: criar um novo registro em movimentacoes[], preenchendo
 * id_movimentacao (sequencial), id_cliente, pontos, tipo e data
 * recebidos por parametro, e incrementar *totalMovimentacoes.
 */

void registrarMovimentacao(Movimentacao movimentacoes[],
                            int *totalMovimentacoes,
                            int id_cliente, int pontos,
                            const char *tipo, const char *data)
{
    int posicao;

    if (movimentacoes == NULL || totalMovimentacoes == NULL ||
        tipo == NULL || data == NULL) {
        printf("Erro: dados invalidos.\n");
        return;
    }

    if (*totalMovimentacoes < 0 ||
        *totalMovimentacoes >= MAX_MOVIMENTACOES) {
        printf("Limite de movimentacoes atingido!\n");
        return;
    }

    posicao = *totalMovimentacoes;

    if (strlen(tipo) >= sizeof(movimentacoes[posicao].tipo) ||
        strlen(data) >= sizeof(movimentacoes[posicao].data)) {
        printf("Erro: texto muito grande.\n");
        return;
    }

    movimentacoes[posicao].id_movimentacao = posicao + 1;
    movimentacoes[posicao].id_cliente = id_cliente;
    movimentacoes[posicao].pontos = pontos;

    strcpy(movimentacoes[posicao].tipo, tipo);
    strcpy(movimentacoes[posicao].data, data);

    (*totalMovimentacoes)++;
}
/*
 * TODO (Pessoa 4): implementar de verdade (opcional, util pra debug).
 * Deve: percorrer movimentacoes[] e imprimir cada registro.
 */


void listarMovimentacoes(Movimentacao movimentacoes[],
                         int totalMovimentacoes)
{
    int i;

    if (movimentacoes == NULL || totalMovimentacoes <= 0) {
        printf("Nenhuma movimentacao cadastrada.\n");
        return;
    }

    if (totalMovimentacoes > MAX_MOVIMENTACOES) {
        printf("Quantidade invalida.\n");
        return;
    }

    printf("\n===== HISTORICO DE MOVIMENTACOES =====\n");

    for (i = 0; i < totalMovimentacoes; i++) {
        printf("\nID: %d\n",
               movimentacoes[i].id_movimentacao);

        printf("Cliente: %d\n",
               movimentacoes[i].id_cliente);

        printf("Pontos: %d\n",
               movimentacoes[i].pontos);

        printf("Tipo: %s\n",
               movimentacoes[i].tipo);

        printf("Data: %s\n",
               movimentacoes[i].data);
    }
}
