#include <stdio.h>
#include <string.h>

int main() {
    int N = 40; // Limite de produto
    int M = 4;  // Quantidade de meses

    int Q = 0; // Controla quantos produtos serão cadastrados.

    int id[40];
    char nomes[40][60];
    char categoria[40][40];
    int preco[40];
    int estoque[40];
    int entradas[40][4];

    int opcao;
    int i, j;
    int repetido;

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

        printf("Escolha uma opcao: \n");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("\n--- CADASTRO DE PRODUTOS ---\n");

                printf("Quantos produtos deseja cadastrar? ");
                scanf("%d", &Q);

                while (Q < 1 || Q > 40) {
                    printf("Quantidade invalida! Digite entre 1 e 40: ");
                    scanf("%d", &Q);
                }

                for (i = 0; i < Q; i++) {
                    printf("\nCadastro do produto %d\n", i + 1);

                    do {
                        repetido = 0;

                        printf("Digite o ID: ");
                        scanf("%d", &id[i]);

                        if (id[i] <= 0) {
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

                    printf("Digite o nome do produto: ");
                    scanf(" %59[^\n]", nomes[i]);

                    do {
                        printf("Digite o preço do produto: \n");
                        scanf("%d", &preco[i]);

                        if (preco[i] <= 0) {
                            printf("Preco invalido! Digite um valor maior que zero.\n");
                        }

                    } while (preco[i] <= 0);

                    printf("Digite a categoria do produto: ");
                    scanf(" %39[^\n]", categoria[i]);

                    do {
                    printf("Digite o preco do produto: ");
                    scanf("%d", &preco[i]);

                    if (preco[i] <= 0) {
                        printf("Preco invalido!\n");
                    }

                } while (preco[i] <= 0);

                // Inicialização do estoque
                estoque[i] = 0;

                // Inicialização das entradas mensais
                for (j = 0; j < M; j++) {
                    entradas[i][j] = -1;
                }

                printf("\nProduto cadastrado com sucesso!\n");
                                    
                }

                break;

            case 2:
                printf("Registro de entradas: \n");
                break;

            case 3:
                printf("Atualização estoque: \n");
                break;

            case 4:
                printf("Listagem de produtos: \n");
                break;

            case 5:
                printf("Ficha completa: \n");
                break;

            case 6:
                printf("Estatistica: \n");
                break;

            case 7:
                printf("ranking top 5: \n");

            case 8:
                printf("Encerrando sistema... \n");
                break;

            default:
                printf("Opção invalida!\n");
        }

    } while (opcao != 8);

    return 0;
}
