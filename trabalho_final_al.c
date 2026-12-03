#include <stdio.h>
#include <string.h>

int main() {
    int N = 40, M = 4, Q = 0;
    int id[40], preco[40], estoque[40];
    char nomes[40][60], categoria[40][40];
    int entradas[40][4];

    int opcao, i, j, repetido, encontrado, codigo;
    int total, hst;
    int qtd, semHist, maior, menor, posMaior, posMenor;
    int normal, baixo, semEstoque;
    int posicaoMaior, ordem, quantidadeNoRanking;
    int continuarBusca, jaApareceu[40];

    float media, pNormal, pBaixo, pSemEstoque;
    double valorTotal;

    do {
        printf("\n========== MENU - ESTOQUE ==========\n");
        printf("1. Cadastrar produtos\n");
        printf("2. Registrar entradas mensais\n");
        printf("3. Atualizar estoque\n");
        printf("4. Listar produtos\n");
        printf("5. Ficha completa\n");
        printf("6. Estatisticas\n");
        printf("7. Ranking Top 5\n");
        printf("8. Sair\n");
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
        printf("\nOpcao invalida! Digite apenas numeros.\n");
        while (getchar() != '\n');
        opcao = 0;
        }

           switch (opcao) {

            case 1:
                printf("\n--- CADASTRO DE PRODUTOS ---\n");
                printf("Quantos produtos deseja cadastrar? ");
                scanf("%d", &Q);

                while (Q < 1 || Q > N) {
                    printf("Digite uma quantidade entre 1 e 40: ");
                    scanf("%d", &Q);
                }

                for (i = 0; i < Q; i++) {
                    printf("\nProduto %d\n", i + 1);

                    do {
                        repetido = 0;
                        printf("ID: ");

                        if (scanf("%d", &id[i]) != 1) {
                            printf("Digite apenas numeros!\n");
                            while (getchar() != '\n');
                            repetido = 1;
                        } else if (id[i] <= 0) {
                            printf("O ID deve ser positivo!\n");
                            repetido = 1;
                        } else {
                            for (j = 0; j < i; j++) {
                                if (id[i] == id[j]) {
                                    printf("Esse ID ja existe!\n");
                                    repetido = 1;
                                }
                            }
                        }
                    } while (repetido == 1);

                    printf("Nome: ");
                    scanf(" %59[^\n]", nomes[i]);

                    printf("Categoria: ");
                    scanf(" %39[^\n]", categoria[i]);

                    do {
                        printf("Preco em centavos: ");
                        scanf("%d", &preco[i]);

                        if (preco[i] <= 0)
                            printf("O preco deve ser maior que zero!\n");

                    } while (preco[i] <= 0);

                    estoque[i] = 0;

                    for (j = 0; j < M; j++)
                        entradas[i][j] = -1;

                    printf("Produto cadastrado!\n");
                }
                break;

            case 2:
                printf("\n--- REGISTRO DE ENTRADAS ---\n");
                printf("ID do produto: ");
                scanf("%d", &codigo);

                encontrado = -1;

                for (i = 0; i < Q; i++) {
                    if (id[i] == codigo)
                        encontrado = i;
                }

                if (encontrado == -1) {
                    printf("Produto nao encontrado!\n");
                } else {
                    for (j = 0; j < M; j++) {
                        do {
                            printf("Entradas do mes %d: ", j + 1);
                            scanf("%d", &entradas[encontrado][j]);

                            if (entradas[encontrado][j] < 0 ||
                                entradas[encontrado][j] > 10000)
                                printf("Digite um valor entre 0 e 10000!\n");

                        } while (entradas[encontrado][j] < 0 ||
                                 entradas[encontrado][j] > 10000);
                    }

                    printf("Entradas registradas!\n");
                }
                break;

            case 3:
                printf("\n--- ATUALIZAR ESTOQUE ---\n");
                printf("ID do produto: ");
                scanf("%d", &codigo);

                encontrado = -1;

                for (i = 0; i < Q; i++) {
                    if (id[i] == codigo)
                        encontrado = i;
                }

                if (encontrado == -1) {
                    printf("Produto nao encontrado!\n");
                } else {
                    do {
                        printf("Quantidade atual em estoque: ");
                        scanf("%d", &estoque[encontrado]);

                        if (estoque[encontrado] < 0 ||
                            estoque[encontrado] > 10000)
                            printf("Digite um valor entre 0 e 10000!\n");

                    } while (estoque[encontrado] < 0 ||
                             estoque[encontrado] > 10000);

                    printf("Estoque atualizado!\n");
                }
                break;

            case 4:
                printf("\n========== LISTAGEM DE PRODUTOS ==========\n");

                if (Q == 0) {
                    printf("Nenhum produto cadastrado!\n");
                } else {
                    for (i = 0; i < Q; i++) {
                        total = 0;
                        hst = 1;

                        for (j = 0; j < M; j++) {
                            if (entradas[i][j] == -1)
                                hst = 0;
                            else
                                total += entradas[i][j];
                        }

                        printf("\nID: %d\n", id[i]);
                        printf("Nome: %s\n", nomes[i]);
                        printf("Categoria: %s\n", categoria[i]);
                        printf("Preco: R$ %.2f\n", preco[i] / 100.0);
                        printf("Estoque: %d\n", estoque[i]);

                        if (hst == 0) {
                            printf("Total de entradas: INCOMPLETO\n");
                            printf("Situacao: SEM HISTORICO\n");
                        } else {
                            printf("Total de entradas: %d\n", total);

                            if (estoque[i] >= 10)
                                printf("Situacao: NORMAL\n");
                            else if (estoque[i] > 0)
                                printf("Situacao: BAIXO\n");
                            else
                                printf("Situacao: SEM ESTOQUE\n");
                        }
                    }
                }
                
                break;

            case 5:
                printf("\n========== FICHA COMPLETA ==========\n");
                printf("ID do produto: ");
                scanf("%d", &codigo);

                encontrado = -1;

                for (i = 0; i < Q; i++) {
                    if (id[i] == codigo)
                        encontrado = i;
                }

                if (encontrado == -1) {
                    printf("Produto nao encontrado!\n");
                } else {
                    total = 0;
                    hst = 1;

                    for (j = 0; j < M; j++) {
                        if (entradas[encontrado][j] == -1)
                            hst = 0;
                        else
                            total += entradas[encontrado][j];
                    }

                    printf("\nID: %d\n", id[encontrado]);
                    printf("Nome: %s\n", nomes[encontrado]);
                    printf("Categoria: %s\n", categoria[encontrado]);
                    printf("Preco: R$ %.2f\n", preco[encontrado] / 100.0);

                    printf("\n--- HISTORICO DE ENTRADAS ---\n");

                    for (j = 0; j < M; j++) {
                        if (entradas[encontrado][j] == -1)
                            printf("Mes %d: NAO LANCADO\n", j + 1);
                        else
                            printf("Mes %d: %d unidades\n",
                                   j + 1, entradas[encontrado][j]);
                    }

                    if (hst == 1)
                        printf("Total de entradas: %d\n", total);
                    else
                        printf("Total de entradas: INCOMPLETO\n");

                    printf("Estoque atual: %d\n", estoque[encontrado]);

                    if (hst == 0)
                        printf("Situacao: SEM HISTORICO\n");
                    else if (estoque[encontrado] >= 10)
                        printf("Situacao: NORMAL\n");
                    else if (estoque[encontrado] > 0)
                        printf("Situacao: BAIXO\n");
                    else
                        printf("Situacao: SEM ESTOQUE\n");
                }
                break;

            case 6:
                printf("\n========== ESTATISTICAS ==========\n");

                if (Q == 0) {
                    printf("Nenhum produto cadastrado!\n");
                } else {
                    total = 0;
                    qtd = 0;
                    semHist = 0;
                    normal = 0;
                    baixo = 0;
                    semEstoque = 0;
                    valorTotal = 0;

                    maior = estoque[0];
                    menor = estoque[0];
                    posMaior = 0;
                    posMenor = 0;

                    for (i = 0; i < Q; i++) {
                        hst = 1;

                        for (j = 0; j < M; j++) {
                            if (entradas[i][j] == -1)
                                hst = 0;
                        }

                        if (hst == 1) {
                            total += estoque[i];
                            qtd++;

                            if (estoque[i] >= 10)
                                normal++;
                            else if (estoque[i] > 0)
                                baixo++;
                            else
                                semEstoque++;
                        } else {
                            semHist++;
                        }

                        valorTotal += (double) estoque[i] * preco[i] / 100.0;

                        if (estoque[i] > maior) {
                            maior = estoque[i];
                            posMaior = i;
                        }

                        if (estoque[i] < menor) {
                            menor = estoque[i];
                            posMenor = i;
                        }
                    }

                    if (qtd > 0) {
                        media = (float) total / qtd;
                        pNormal = (float) normal * 100 / qtd;
                        pBaixo = (float) baixo * 100 / qtd;
                        pSemEstoque = (float) semEstoque * 100 / qtd;

                        printf("Media de estoque: %.2f\n", media);
                        printf("Normal: %.2f%%\n", pNormal);
                        printf("Baixo: %.2f%%\n", pBaixo);
                        printf("Sem estoque: %.2f%%\n", pSemEstoque);
                    } else {
                        printf("Nao existem produtos com historico completo.\n");
                    }

                    printf("Maior estoque: %s (ID: %d) - %d unidades\n",
                           nomes[posMaior], id[posMaior], maior);

                    printf("Menor estoque: %s (ID: %d) - %d unidades\n",
                           nomes[posMenor], id[posMenor], menor);

                    printf("Valor total do estoque: R$ %.2f\n", valorTotal);
                    printf("Produtos sem historico: %d\n", semHist);
                }
                break;

            case 7:
                printf("\n========== RANKING TOP 5 ==========\n");

                for (i = 0; i < Q; i++)
                    jaApareceu[i] = 0;

                quantidadeNoRanking = 0;
                continuarBusca = 1;

                for (ordem = 0; ordem < 5 && continuarBusca == 1; ordem++) {
                    posicaoMaior = -1;

                    for (i = 0; i < Q; i++) {
                        hst = 1;

                        for (j = 0; j < M; j++) {
                            if (entradas[i][j] == -1)
                                hst = 0;
                        }

                        if (hst == 1 && jaApareceu[i] == 0) {
                            if (posicaoMaior == -1 ||
                                estoque[i] > estoque[posicaoMaior])
                                posicaoMaior = i;
                        }
                    }

                    if (posicaoMaior != -1) {
                        quantidadeNoRanking++;

                        printf("\n%d lugar: %s\n",
                               quantidadeNoRanking, nomes[posicaoMaior]);
                        printf("ID: %d\n", id[posicaoMaior]);
                        printf("Estoque: %d unidades\n", estoque[posicaoMaior]);

                        jaApareceu[posicaoMaior] = 1;
                    } else {
                        continuarBusca = 0;
                    }
                }

                if (quantidadeNoRanking == 0)
                    printf("Nenhum produto possui historico completo.\n");

                break;

            case 8:
                printf("Encerrando sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 8);

    return 0;
}
