
#include <stdio.h>
#include <time.h>
#include "beneficio.h"
#include "movimentacao.h"

#define PONTOS_BENEFICIO_100 100
#define PONTOS_BENEFICIO_200 200
#define PONTOS_BENEFICIO_500 500

#define PONTOS_MINIMO_SORTEIO 500

// Funcao auxiliar para limpar o buffer de entrada
static void limparBufferEntrada(void)
{
    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF) {
    }
}

// Solicita o ID do cartao, permite escolher um beneficio, verifica se existem pontos suficientes, desconta os pontos e registra a movimentacao como Debito.

void resgatarBeneficio(
    Fidelidade fidelidades[],
    int totalFidelidades,
    Movimentacao movimentacoes[],
    int *totalMovimentacoes
)
{
    int idFidelidade;
    int opcaoBeneficio;
    int indiceFidelidade = -1;
    int pontosNecessarios = 0;

    char data[11];

    time_t agora;
    struct tm *dataAtual;

    printf("\n===== RESGATAR BENEFICIO =====\n");

    // Verifica se existem cartoes cadastrados
    if (fidelidades == NULL || totalFidelidades <= 0) {
        printf("Nenhum cartao de fidelidade cadastrado!\n");
        return;
    }

    // Verifica se podemos acessar o historico
    if (movimentacoes == NULL || totalMovimentacoes == NULL) {
        printf("Erro ao acessar as movimentacoes!\n");
        return;
    }

    // Verifica se ainda existe espaco para movimentacoes
    if (*totalMovimentacoes >= MAX_MOVIMENTACOES) {
        printf("Limite de movimentacoes atingido!\n");
        return;
    }

    // Solicita o ID do cartao
    printf("Digite o ID do cartao: ");

    if (scanf("%d", &idFidelidade) != 1) {
        limparBufferEntrada();
        printf("ID invalido!\n");
        return;
    }

    limparBufferEntrada();

    // Procura o cartao de fidelidade
    for (int i = 0; i < totalFidelidades; i++) {

        if (fidelidades[i].id_fidelidade == idFidelidade &&
            fidelidades[i].ativo == 1) {

            indiceFidelidade = i;
            break;
        }
    }

    // Verifica se o cartao foi encontrado
    if (indiceFidelidade == -1) {
        printf("Cartao nao encontrado ou inativo!\n");
        return;
    }

    // Apresenta os beneficios disponiveis
    printf("\n===== BENEFICIOS DISPONIVEIS =====\n");

    printf("1. Beneficio de 100 pontos\n");
    printf("2. Beneficio de 200 pontos\n");
    printf("3. Beneficio de 500 pontos\n");

    printf("\nEscolha um beneficio: ");

    if (scanf("%d", &opcaoBeneficio) != 1) {
        limparBufferEntrada();
        printf("Opcao invalida!\n");
        return;
    }

    limparBufferEntrada();

    // Define a quantidade de pontos necessaria
    switch (opcaoBeneficio) {

        case 1:
            pontosNecessarios = PONTOS_BENEFICIO_100;
            break;

        case 2:
            pontosNecessarios = PONTOS_BENEFICIO_200;
            break;

        case 3:
            pontosNecessarios = PONTOS_BENEFICIO_500;
            break;

        default:
            printf("Beneficio inexistente!\n");
            return;
    }

    // Verifica se o cliente possui pontos suficientes
    if (fidelidades[indiceFidelidade].pontos < pontosNecessarios) {

        printf("\nPontos insuficientes!\n");

        printf("Pontos atuais: %d\n",
               fidelidades[indiceFidelidade].pontos);

        printf("Pontos necessarios: %d\n",
               pontosNecessarios);

        printf("Faltam: %d pontos\n",
               pontosNecessarios -
               fidelidades[indiceFidelidade].pontos);

        return;
    }

    // Obtem a data atual
    agora = time(NULL);
    dataAtual = localtime(&agora);

    if (dataAtual == NULL) {
        printf("Nao foi possivel obter a data!\n");
        return;
    }

    strftime(data, sizeof(data), "%d/%m/%Y", dataAtual);

    // Desconta os pontos do cartao
    fidelidades[indiceFidelidade].pontos -= pontosNecessarios;

    // Registra a movimentacao como debito
    registrarMovimentacao(
        movimentacoes,
        totalMovimentacoes,
        fidelidades[indiceFidelidade].id_cliente,
        pontosNecessarios,
        "Debito",
        data
    );

    // Apresenta o resultado
    printf("\nBeneficio resgatado com sucesso!\n");

    printf("Pontos utilizados: %d\n", pontosNecessarios);

    printf("Saldo restante: %d\n",
           fidelidades[indiceFidelidade].pontos);
}


void consultarSorteio(
    Cliente clientes[],
    int totalClientes,
    Fidelidade fidelidades[],
    int totalFidelidades
)
{
    int totalParticipantes = 0;

    printf("\n===== CONSULTAR SORTEIO =====\n");

    // Verifica se existem dados para realizar a consulta
    if (clientes == NULL || fidelidades == NULL ||
        totalClientes <= 0 || totalFidelidades <= 0) {

        printf("Nenhum cliente cadastrado!\n");
        return;
    }

    // Percorre todos os cartoes de fidelidade
    for (int i = 0; i < totalFidelidades; i++) {

        // Verifica se o cartao esta ativo e possui pontos suficientes
        if (fidelidades[i].ativo == 1 &&
            fidelidades[i].pontos >= PONTOS_MINIMO_SORTEIO) {

            int indiceCliente = -1;

            // Procura o cliente relacionado ao cartao
            for (int j = 0; j < totalClientes; j++) {

                if (clientes[j].id_cliente ==
                    fidelidades[i].id_cliente &&
                    clientes[j].ativo == 1) {

                    indiceCliente = j;
                    break;
                }
            }

            // Verifica se o cliente foi encontrado
            if (indiceCliente != -1) {

                printf("\nCliente qualificado: %s\n",
                       clientes[indiceCliente].nome);

                printf("ID do cliente: %d\n",
                       clientes[indiceCliente].id_cliente);

                printf("Pontos acumulados: %d\n",
                       fidelidades[i].pontos);

                totalParticipantes++;
            }
        }
    }

    // Verifica se existem participantes
    if (totalParticipantes == 0) {

        printf("\nNenhum cliente qualificado para o sorteio.\n");

    } else {

        printf("\nTotal de participantes: %d\n",
               totalParticipantes);
    }
}
