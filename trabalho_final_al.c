#include<stdio.h>
#include<string.h>

int main(){
    int N = 40; // Limite de produto
    int M = 4; // Quantidade de mesas 

    int Q = 0; // Controla quantos produtos serão cadastrados.

    int id[40];
    char nomes[40][60];
    char categoria[40][40];
    int preco[40];
    int estoque[40];
    int entradas[40][4];

    int opcao;
    int i, j;

    do{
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
    
        switch (opcao)
        {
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

                printf("Digite o ID: ");
                scanf("%d", &id[i]);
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