
#ifndef BENEFICIO_H
#define BENEFICIO_H

#include "estruturas.h"

void resgatarBeneficio(
    Fidelidade fidelidades[],
    int totalFidelidades,
    Movimentacao movimentacoes[],
    int *totalMovimentacoes
);

void consultarSorteio(
    Cliente clientes[],
    int totalClientes,
    Fidelidade fidelidades[],
    int totalFidelidades
);

#endif

