
#include <stdio.h>
#include <string.h>

int main() {
    int N = 40; // Limite de produtos
    int M = 4;  // Quantidade de meses

    int Q = 0; // Quantidade de produtos cadastrados

    int id[40];
    char nomes[40][60];
    char categoria[40][40];
    int preco[40];
    int estoque[40];
    int entradas[40][4];

    int opcao;
    int i, j;
    int repetido;
    int encontrado;
    int codigo;
    int total;
    int hst;

    do {
        printf("\n==============================\n");
        printf("       MENU - ESTOQUE\n");
        printf("==============================\n");
        printf("1. Cadastrar produtos\n");
        printf("2. Registrar entradas mensais\n");
        printf("3. Atualizar o estoque\n");
        printf("4. Listar produtos\n");
        printf("5. Ficha completa\n");
        printf("6. Estatisticas\n");
        printf("7. Ranking Top 5\n");
        printf("8. Sair\n");
        printf("==============================\n");

        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:
                printf("\n--- CADASTRO DE PRODUTOS ---\n");

                printf("Quantos produtos deseja cadastrar? ");
                scanf("%d", &Q);

                while (Q < 1 || Q > N) {
                    printf("Quantidade invalida! Digite entre 1 e 40: ");
                    scanf("%d", &Q);
                }

                for (i = 0; i < Q; i++) {

                    printf("\nCadastro do produto %d\n", i + 1);

                    // Validacao do ID
                   
                do {
                    repetido = 0;

                    printf("Digite o ID: ");

                    if (scanf("%d", &id[i]) != 1) {
                        printf("Entrada invalida! Digite apenas numeros.\n");

                        while (getchar() != '\n');

                        repetido = 1;

                    } else if (id[i] <= 0) {
                        repetido = 1;
                        printf("O ID deve ser positivo!\n");

                    } else {
                        for (j = 0; j < i; j++) {
                            if (id[i] == id[j]) {
                                repetido = 1;
                                printf("Esse ID ja existe!\n");
                            }
                        }
                    }

                } while (repetido == 1);


                    // Cadastro do nome
                    printf("Digite o nome do produto: ");
                    scanf(" %59[^\n]", nomes[i]);

                    // Cadastro da categoria
                    printf("Digite a categoria do produto: ");
                    scanf(" %39[^\n]", categoria[i]);

                    // Validacao do preco
                    do {
                        printf("Digite o preco do produto em centavos: ");
                        scanf("%d", &preco[i]);

                        if (preco[i] <= 0) {
                            printf("Preco invalido! Digite um valor maior que zero.\n");
                        }

                    } while (preco[i] <= 0);

                    // Inicializacao do estoque
                    estoque[i] = 0;

                    // Inicializacao das entradas mensais
                    for (j = 0; j < M; j++) {
                        entradas[i][j] = -1;
                    }

                    printf("\nProduto cadastrado com sucesso!\n");
                }

                break;

            case 2:
                printf("\n--- REGISTRO DE ENTRADAS ---\n");

                printf("Digite o ID do produto: ");
                scanf("%d", &codigo);

                encontrado = -1;

                // Localizar o produto
                for (i = 0; i < Q; i++) {
                    if (id[i] == codigo) {
                        encontrado = i;
                    }
                }

                if (encontrado == -1) {
                    printf("Produto nao encontrado!\n");

                } else {
                    printf("\nProduto encontrado: %s\n", nomes[encontrado]);

                    // Registrar entradas dos quatro meses
                    for (j = 0; j < M; j++) {
                        do {
                            printf("Digite a quantidade de entradas do mes %d: ", j + 1);
                            scanf("%d", &entradas[encontrado][j]);

                            if (entradas[encontrado][j] < 0 ||
                                entradas[encontrado][j] > 10000) {
                                printf("Quantidade invalida! Digite entre 0 e 10000.\n");
                            }

                        } while (entradas[encontrado][j] < 0 ||
                                 entradas[encontrado][j] > 10000);
                    }

                    printf("\nEntradas registradas com sucesso!\n");
                }

                break;

            case 3:
                printf("\n--- ATUALIZAR ESTOQUE ---\n");

                printf("Digite o ID do produto: ");
                scanf("%d", &codigo);

                encontrado = -1;

                // Localizar o produto
                for (i = 0; i < Q; i++) {
                    if (id[i] == codigo) {
                        encontrado = i;
                    }
                }

                if (encontrado == -1) {
                    printf("Produto nao encontrado!\n");

                } else {
                    printf("\nProduto encontrado: %s\n", nomes[encontrado]);

                    // Validar quantidade em estoque
                    do {
                        printf("Digite a quantidade atual em estoque: ");
                        scanf("%d", &estoque[encontrado]);

                        if (estoque[encontrado] < 0 ||
                            estoque[encontrado] > 10000) {
                            printf("Quantidade invalida! Digite entre 0 e 10000.\n");
                        }

                    } while (estoque[encontrado] < 0 ||
                             estoque[encontrado] > 10000);

                    printf("Estoque atualizado com sucesso!\n");
                }

                break;

            // OPCAO 4 - LISTAR PRODUTOS
            case 4: {
                printf("\n========== LISTAGEM DE PRODUTOS ==========\n");

                if (Q == 0) {
                    printf("Nenhum produto cadastrado!\n");

                } else {
                    for (i = 0; i < Q; i++) {

                        total = 0;
                        hst = 1;

                        // Verificar o historico dos quatro meses
                        for (j = 0; j < M; j++) {

                            if (entradas[i][j] == -1) {
                                hst = 0;

                            } else {
                                total = total + entradas[i][j];
                            }
                        }

                        printf("\n------------------------------------------\n");
                        printf("ID: %d\n", id[i]);
                        printf("Nome: %s\n", nomes[i]);
                        printf("Categoria: %s\n", categoria[i]);
                        printf("Preco: R$ %.2f\n", preco[i] / 100.0);
                        printf("Estoque atual: %d\n", estoque[i]);

                        // Verificar historico e situacao
                        if (hst == 0) {
                            printf("Total de entradas: INCOMPLETO\n");
                            printf("Situacao: SEM HISTORICO\n");

                        } else {
                            printf("Total de entradas: %d\n", total);

                            if (estoque[i] >= 10) {
                                printf("Situacao: NORMAL\n");

                            } else if (estoque[i] > 0) {
                                printf("Situacao: BAIXO\n");

                            } else {
                                printf("Situacao: SEM ESTOQUE\n");
                            }
                        }
                    }
                }

                printf("\n==========================================\n");

                break;
            }
            
            case 5: {
                printf("\n========== FICHA COMPLETA ==========\n");

                printf("Digite o ID do produto: ");
                scanf("%d", &codigo);

                encontrado = -1;

                // Localizar o produto
                for (i = 0; i < Q; i++) {
                    if (id[i] == codigo) {
                        encontrado = i;
                    }
                }

                if (encontrado == -1) {
                    printf("Produto nao encontrado!\n");

                } else {

                    total = 0;
                    hst = 1;

                    // Verificar o historico e calcular o total
                    for (j = 0; j < M; j++) {

                        if (entradas[encontrado][j] == -1) {
                            hst = 0;
                        } else {
                            total = total + entradas[encontrado][j];
                        }
                    }

                    printf("\n------------------------------------\n");
                    printf("         DADOS DO PRODUTO\n");
                    printf("------------------------------------\n");

                    printf("ID: %d\n", id[encontrado]);
                    printf("Nome: %s\n", nomes[encontrado]);
                    printf("Categoria: %s\n", categoria[encontrado]);
                    printf("Preco: R$ %.2f\n", preco[encontrado] / 100.0);

                    printf("\n--- HISTORICO DE ENTRADAS ---\n");

                    for (j = 0; j < M; j++) {

                        if (entradas[encontrado][j] == -1) {
                            printf("Mes %d: NAO LANCADO\n", j + 1);
                        } else {
                            printf("Mes %d: %d unidades\n",
                                j + 1, entradas[encontrado][j]);
                        }
                    }

                    if (hst == 1) {
                        printf("Total de entradas: %d unidades\n", total);
                    } else {
                        printf("Total de entradas: INCOMPLETO\n");
                    }

                    printf("\nEstoque atual: %d unidades\n", estoque[encontrado]);

                    // Verificar situacao do produto
                    if (hst == 0) {
                        printf("Situacao: SEM HISTORICO\n");

                    } else if (estoque[encontrado] >= 10) {
                        printf("Situacao: NORMAL\n");

                    } else if (estoque[encontrado] > 0) {
                        printf("Situacao: BAIXO\n");

                    } else {
                        printf("Situacao: SEM ESTOQUE\n");
                    }

                    printf("------------------------------------\n");
                }

                break;
            }

            case 6:
                printf("Estatisticas:\n");
                break;

            case 7:
                printf("Ranking Top 5:\n");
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
