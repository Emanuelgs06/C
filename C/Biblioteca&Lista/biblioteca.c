#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> //aprender depois

#define MAX_LIVROS 10

    typedef struct
    {
        int id;
        char titulo[100];
        char autor[100];
        int ano;
        int disponivel;
    } Livro;

int main() {

    int resp = 0;
    int totalLivros = 0;
    Livro biblioteca[MAX_LIVROS];

    //CARREGAR ARQUIVO
    FILE *arquivo = fopen("biblioteca.dat", "rb");
    if (arquivo != NULL)
    {
        totalLivros = fread(biblioteca, sizeof(Livro), MAX_LIVROS, arquivo);
        fclose(arquivo);
    }

    do
    {
        
        //OPÇÕES MENU
        printf("==================================\n");
        printf("BIBLIOTECA VIRTUAL\n");
        printf("==================================\n");
        printf("1 - Cadastrar Livro\n");
        printf("2 - Listar Livros\n");
        printf("3 - Busca por Id\n");
        printf("4 - Alugar Livro\n");
        printf("5 - Devolver Livro\n");
        printf("6 - Salvar\n");
        printf("7 - Remover Livro\n");
        printf("0 - Sair\n");
        scanf("%d", &resp);
        printf("\n");

        //MENU 
        switch (resp)
        {
            case 1:

                if (totalLivros < MAX_LIVROS)
                {
                    int idExiste = 0;
                    int novoId;

                    
                    printf("Digite o Id:\n");
                    scanf("%d", &novoId);    
                    
                    for (int i = 0; i < totalLivros; i++) {
                        if (biblioteca[i].id == novoId) {
                            idExiste = 1;
                        
                            break;
                        }
                   }
                   if (idExiste == 1)
                   {
                        printf("ERRO: ID ja esta cadastrado\n");
                        break;
                   
                    } else {
                    
                    biblioteca[totalLivros].id = novoId;

                    printf("Digite o Titulo:\n");
                    scanf("%s", biblioteca[totalLivros].titulo);
                    
                    printf("Digite o Autor:\n");
                    scanf("%s", biblioteca[totalLivros].autor);
                    
                    printf("Digite o Ano:\n");
                    scanf("%d", &biblioteca[totalLivros].ano);
                    
                    printf("Livro cadastrado com Sucesso\n");
                    
                    biblioteca[totalLivros].disponivel = 1;
                   
                    totalLivros++;
                
                    
                }
                   
                } else {
                    printf("Erro: Maximo de Livros atingido\n");
                }

                break;
            
            case 2: {
                int numeroLivro = 1;
            
                if (totalLivros == 0)
                {
                    printf("Nenhum livro cadastrado\n");
                } else {
                
                    for (int i = 0; i < totalLivros; i++)
                    { 
                        printf("==================================\n");
                        printf("============ Livro %d =============\n", numeroLivro);
                        printf("==================================\n");
                        printf("ID: %d \n", biblioteca[i].id);
                        printf("TITULO: %s \n", biblioteca[i].titulo);
                        printf("AUTOR: %s \n", biblioteca[i].autor);
                        printf("ANO: %d \n", biblioteca[i].ano);
                        printf("STATUS: %s", biblioteca[i].disponivel == 1 ? "Disponivel\n" : "Indisponivel\n");
                        printf("\n\n");
                        numeroLivro++;

                    }
                    
                }

                break;
            }

            case 3: {
            
                int idBuscado;
                int encontrei = 0; 

                printf("Digite o ID desejado\n");
                scanf("%d", &idBuscado);

                for (int i = 0; i < totalLivros; i++)
                {
                    if (biblioteca[i].id == idBuscado)
                    {
                        printf("Livro encontrado: %s\n", biblioteca[i].titulo);
                        encontrei = 1;
                        break;
                    }
                }

                if (encontrei == 0)
                {
                    printf("ID nao encontrado\n");
                }
            
                break;
            }

            case 4: {
                
                int livrosAlugados = 0;
                int alugarLivro;
                int livrosDisponiveis = 0;
                

                //array livros disponiveis
                    for (int i = 0; i < totalLivros; i++)
                    {
                       if(biblioteca[i].disponivel == 1) 
                       {
                            printf("ID %d | %s\n", biblioteca[i].id, biblioteca[i].titulo);
                            livrosDisponiveis ++;
                        }
                    }

                    if (livrosDisponiveis == 0)
                    {
                        printf("Nenhum livro disponivel\n");
                        break;
                    }

                //Alugar pelo ID
                printf("Solicite pelo ID\n");
                scanf("%d", &alugarLivro);
                
                
                    for (int i = 0; i < totalLivros; i++)
                    {
                        if (biblioteca[i].id == alugarLivro && biblioteca[i].disponivel == 1)
                        {
                            printf("%s\n", biblioteca[i].titulo);
                            printf("Livro alugado com sucesso\n");
                            livrosAlugados = 1;
                            biblioteca[i].disponivel = 0;
                            break;
                        }
                                                
                    }

                    if (livrosAlugados == 0)
                    {
                        printf("Livro indisponivel\n");
                    }
                break;
            }

            case 5: 
            { 
                int livrosAlugados = 0;
                int devolverLivro = 0;
                int livrosDevolvidos = 0;
                
                //mostrar livros alugados
                for (int i = 0; i < totalLivros; i++)
                {
                    if (biblioteca[i].disponivel == 0)
                    {
                        printf("ID %d | %s", biblioteca[i].id, biblioteca[i].titulo);
                        livrosAlugados++;
                    }   
                }

                if (livrosAlugados == 0)
                {
                    printf("Nenhum livro alugado\n");
                    break;
                }

                //devolução por ID
                printf("Digite o ID");
                scanf("%d", &devolverLivro);

                for (int i = 0; i < totalLivros; i++)
                {
                    if (biblioteca[i].id == devolverLivro && biblioteca[i].disponivel == 0)
                    {
                        printf("%s\n", biblioteca[i].titulo);
                        printf("Livro devolvido com sucesso\n");
                        livrosDevolvidos = 1;
                        biblioteca[i].disponivel = 1;
                        break;
                    }    
                }
                
                if (livrosDevolvidos == 0)
                {
                    printf("ID indisponivel\n");
                }
                break;
            }

            case 6: {
                FILE *arquivo = fopen("biblioteca.dat", "wb");
                fwrite(biblioteca, sizeof(Livro), totalLivros, arquivo);
                fclose(arquivo);
                printf("Salvo com Sucesso\n");
                break;
            }

            case 7: {
                int removerLivro;
                int posicao = -1;
                
                if (totalLivros == 0)
                {
                    printf("Nenhum livro cadastrado\n");
                    break;
                
                } else {
                    
                    printf("LIVROS CADASTRADOS\n");
                    
                    for (int i = 0; i < totalLivros; i++) {
                        printf("ID %d | %s\n", biblioteca[i].id,biblioteca[i].titulo);
                    }

                }


                printf("Digite o ID do Livro que quer remover\n");
                scanf("%d", &removerLivro);

                for (int i = 0; i < totalLivros; i++)
                {
                    if (removerLivro == biblioteca[i].id)
                    {
                        posicao = i;
                        break;
                    }
                }

                if (posicao == -1) 
                {
                    printf("Livro não encontrado\n");
                    break;
                }

                for (int i = posicao; i < totalLivros - 1; i++)
                {
                    biblioteca[i] = biblioteca [i + 1];
                }
                
                totalLivros --;
                                
                printf("Livro removido com sucesso\n");

                break;
            }

            case 0:
                printf("Saindo...\n");
                break;
            
            default:
                printf("Opção invalida\n");
                break;
            }

    } while (resp != 0);


    return 0;
}