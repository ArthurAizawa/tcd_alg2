#include <stdio.h>
#include <windows.h>
#include <stdbool.h>
#include <stdlib.h>
#include "funcoes.h"

int main()
{
    LARGE_INTEGER frequency;
    LARGE_INTEGER inicio, fim;
    double elapsedtime;
    
    
    int opc;
    bool sair = false;
    bool opc3 = false;
    char path[70];
    int *numeros = NULL;
    int tam;
    int quantidade;
    
    do 
    {
        printf("\n========= MENU PRINCIPAL =========\n");
        printf("1. Carregar arquivo de dados\n");
        printf("2. Buscar elemento (linear ou binaria)\n");
        printf("3. Ordenar dados (Insert., Bubble, Selection, Merge, Quick, EXTRA)\n");
        printf("4. Gerar relatorio (Log)\n");
        printf("5. Sair\n");
        printf("==================================\n");
        printf("Escolha: ");
        scanf("%d", &opc);


        switch(opc)  
        {         
            case 1:
                path[50];
                quantidade = 0;
                printf("Digite o nome do arquivo: ");
                scanf("%49s", path);

                bool resultado = carregarArquivo(path, &numeros, &quantidade);

                //verifica pelo return da funcao se o arquivo foi carregado ou nao
                if(resultado == true)
                {
                    tam = quantidade;
                    printf("Arquivo carregado.");
                    break;
                }
                
                break;

            case 2:
                if (!resultado) {
                    printf(" Aviso: Voce deve carregar um arquivo (Opcao 1) antes de buscar.\n");
                } else {
                    int subopc; 
                    int x;
                    printf("Escolha um numero para buscar: ");
                    scanf("%d", &x);
                    printf("1. Busca Linear\n2. Busca Binaria\n"); 
                    printf("Escolha: ");
                    scanf("%d", &subopc);
                    
                    if (subopc == 1) 
                    {
                        int res = buscaLinear(numeros, tam, x);
                        printf("%d", res);
                    } else if (subopc == 2) 
                    {
                        int res = buscaBinaria(numeros, tam, x);
                        printf("%d", res);
                    } else 
                    {
                        printf("Opcao Invalida\n");
                    }
                }
                break;
            
                case 3:
                 
                  if (!resultado) 
                {
                    printf("Aviso: Voce deve carregar um arquivo (Opcao 1) antes de buscar.\n");
                } else {
                    opc3=true;
                
                    printf("\n--- SUBMENU ORDENACAO ---\n"); 
                    printf("1. Insertion Sort\n2. Bubble Sort\n3. Selection Sort\n");
                    printf("4. Merge Sort\n5. Quick Sort\n6. EXTRA\n");
                    int subopc;
                    scanf("%d", &subopc);

                    //tem que fazer verificacao para saber se o arquivo ja foi ordenado e salvado para nao estourar o buffer
                    switch (subopc)
                        {
                        
                        case 1:

                            for(int i = 0; i<100; i++)
                            {
                            double soma = 0;
                            double med = 0;

                            QueryPerformanceFrequency(&frequency);
                            QueryPerformanceCounter(&inicio);
                            //InsertSort (vet, n);
                            InsertSort(numeros, tam);
                            QueryPerformanceCounter(&fim);
                            elapsedtime = (fim.QuadPart - inicio.QuadPart) * 1000.0 / frequency.QuadPart;
                            
                            soma += elapsedtime;
                            med = soma/i+1;
                            }
                            break;

                     case 2:
                    {
                        BubbleSort(numeros, tam);

                        printf("Deseja salvar arquivo ordenado? (s/n)");
                        char salvar;
                        scanf(" %c", &salvar);

                        if(salvar == 's' || salvar == 'S')
                        {
                            char novoArquivo[200];

                            gerarNomeAlgoritmo(path, "_bubblesort", novoArquivo);
                            salvarArquivo(novoArquivo, numeros, tam);
                        }
                        break;
                    }

                    case 3:
                    {
                        SelectionSort(numeros, tam);

                        printf("Deseja salvar arquivo ordenado? (s/n)");
                        char salvar;
                        scanf(" %c", &salvar);

                        if(salvar == 's' || salvar == 'S')
                        {
                            char novoArquivo[200];

                            gerarNomeAlgoritmo(path, "_selectionsort", novoArquivo);
                            salvarArquivo(novoArquivo, numeros, tam);
                        }
                        break;
                    }

                    case 4:
                    {
                        MergeSort(numeros, 0, tam - 1);

                        for(int i = 0; i < tam; i++)
                            printf("%d ", numeros[i]);

                        printf("\nDeseja salvar arquivo ordenado? (s/n)");

                        char salvar;
                        scanf(" %c", &salvar);

                        if(salvar == 's' || salvar == 'S')
                        {
                            char novoArquivo[200];

                            gerarNomeAlgoritmo(path, "_mergesort", novoArquivo);
                            salvarArquivo(novoArquivo, numeros, tam);
                        }

                        break;
                    }

                    case 5:
                    {
                        QuickSort(numeros, 0, tam-1);

                        for(int i = 0; i < tam; i++)
                            printf("%d ", numeros[i]);

                        printf("\nDeseja salvar arquivo ordenado? (s/n)");

                        char salvar;
                        scanf(" %c", &salvar);

                        if(salvar == 's' || salvar == 'S')
                        {
                            char novoArquivo[200];

                            gerarNomeAlgoritmo(path, "_quicksort", novoArquivo);
                            salvarArquivo(novoArquivo, numeros, tam);
                        }

                        break;
                        }
                        case 6:
                           
                            extra(numeros, 0, tam-1);

                            printf("Deseja salvar arquivo ordenado? (s/n)");
                            char salvar;
                            scanf(" %c", &salvar);

                            if(salvar == 's' || salvar == 'S')
                            {
                                char novoArquivo[200];

                                gerarNomeAlgoritmo(path, "_introsort", novoArquivo);
                                salvarArquivo(novoArquivo, numeros, tam);
                            }

                            break;

                        
                        
                        default:
                            break;

                    }
                }
                
                free(numeros);

                break;

            case 4:
                if (!opc3 ) {
                    printf("Nenhum Algoritimo foi executado, Retorne (Opcao 3).\n");
                } else {
                    printf("Gerando Relatorio (LOG)...\n");

                    //GerarLog(med, *ap);
                    
                }
                break;

            case 5:
                
                free(numeros);
                printf("falo");
                sair = true; 
                break;
                
            default:
                printf("Opcao inexistente.\n");
                break;
        }
    } while(sair == false); 
    
  
    return 0;
}