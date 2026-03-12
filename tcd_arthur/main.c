#include <stdio.h>
#include <windows.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "funcoes.h"

/*
Programa principal responsável por:
1) Carregar dados de um arquivo
2) Executar buscas
3) Executar algoritmos de ordenação
4) Medir o tempo médio de execução dos algoritmos (100 execuções)
5) Gerar um arquivo de log com os resultados
*/

int main()
{
    // Estruturas usadas pelo Windows para medição de tempo de alta precisão
    LARGE_INTEGER frequency;
    LARGE_INTEGER inicio, fim;

    double elapsedtime;

    // Obtém a frequência do contador de alta precisão
    QueryPerformanceFrequency(&frequency);

    int opc;

    // Controle do loop principal do menu
    bool sair = false;

    // Indica se algum algoritmo já foi executado
    bool opc3 = false;

    // Indica se o arquivo foi carregado com sucesso
    bool resultado = false;

    // Caminho do arquivo a ser carregado
    char path[70];

    // Vetor que armazenará os números lidos do arquivo
    int *numeros = NULL;

    // Tamanho do vetor
    int tam = 0;

    // Quantidade de números lidos do arquivo
    int quantidade = 0;

    // Tempo médio calculado das execuções
    double med = 0;

    // Nome do algoritmo utilizado
    char algoritmo[50] = "";

    do
    {
        // Menu principal do programa
        printf("\n========= MENU PRINCIPAL =========\n");
        printf("1. Carregar arquivo de dados\n");
        printf("2. Buscar elemento (linear ou binaria)\n");
        printf("3. Ordenar dados\n");
        printf("4. Gerar relatorio (Log)\n");
        printf("5. Sair\n");
        printf("==================================\n");

        printf("Escolha: ");
        scanf("%d", &opc);

        switch(opc)
        {

        // CARREGAMENTO DO ARQUIVO
        case 1:

            quantidade = 0;

            printf("Digite o nome do arquivo: ");
            scanf("%69s", path);

            // Carrega os dados do arquivo para o vetor
            resultado = carregarArquivo(path, &numeros, &quantidade);

            if(resultado)
            {
                tam = quantidade;
                printf("Arquivo carregado com %d numeros.\n", tam);
            }
            else
            {
                printf("Erro ao carregar arquivo.\n");
            }

            break;

        // BUSCA DE ELEMENTOS
        case 2:

            // Verifica se o arquivo foi carregado
            if (!resultado)
            {
                printf("Carregue um arquivo primeiro.\n");
            }
            else
            {
                int subopc;
                int x;

                printf("Digite o numero a buscar: ");
                scanf("%d", &x);

                printf("1. Busca Linear\n2. Busca Binaria\n");
                scanf("%d", &subopc);

                if (subopc == 1)
                {
                    int res = buscaLinear(numeros, tam, x);
                    printf("Resultado: %d\n", res);
                }
                else if (subopc == 2)
                {
                    int res = buscaBinaria(numeros, tam, x);
                    printf("Resultado: %d\n", res);
                }
                else
                {
                    printf("Opcao invalida\n");
                }
            }

            break;

        // EXECUÇÃO DOS ALGORITMOS DE ORDENAÇÃO
        case 3:

            if (!resultado)
            {
                printf("Carregue um arquivo primeiro.\n");
            }
            else
            {
                opc3 = true;

                printf("\n--- SUBMENU ORDENACAO ---\n");
                printf("1. Insertion Sort\n");
                printf("2. Bubble Sort\n");
                printf("3. Selection Sort\n");
                printf("4. Merge Sort\n");
                printf("5. Quick Sort\n");
                printf("6. CountingSort\n");

                int subopc;
                scanf("%d", &subopc);

                double soma = 0;
                char salvar;
                

                /*
                O algoritmo é executado 100 vezes para calcular
                o tempo médio de execução.
                */
                for(int i = 0; i < 100; i++)
                {
                    // cria uma cópia do vetor original
                    int *copia = malloc(tam * sizeof(int));

                    memcpy(copia, numeros, tam * sizeof(int));

                    QueryPerformanceCounter(&inicio);

                    // Executa o algoritmo escolhido
                    switch(subopc)
                    {
                        case 1:
                            InsertSort(copia, tam);
                            strcpy(algoritmo, "Insertion Sort");
                            break;

                        case 2:
                            BubbleSort(copia, tam);
                            strcpy(algoritmo, "Bubble Sort");
                            break;

                        case 3:
                            SelectionSort(copia, tam);
                            strcpy(algoritmo, "Selection Sort");
                            break;

                        case 4:
                            MergeSort(copia, 0, tam-1);
                            strcpy(algoritmo, "Merge Sort");
                            break;

                        case 5:
                            QuickSort(copia, 0, tam-1);
                            strcpy(algoritmo, "Quick Sort");
                            break;

                        case 6:
                            CountingSort(copia, tam);
                            strcpy(algoritmo, "Couting Sort");
                            break;

                        default:
                            printf("Opcao invalida\n");
                            free(copia);
                            continue;
                    }

                    QueryPerformanceCounter(&fim);

                    // calcula o tempo de execução em milissegundos
                    elapsedtime =
                        (fim.QuadPart - inicio.QuadPart) * 1000.0 / frequency.QuadPart;

                    soma += elapsedtime;

                    free(copia);
                }

                // cálculo do tempo médio
                med = soma / 100;

                printf("Tempo medio (%s): %.6f ms\n", algoritmo, med);

                // ordena o vetor original apenas uma vez para mostrar
                if(subopc == 1) 
                {
                    InsertSort(numeros, tam);
                    printf("Deseja salvar arquivo ordenado? (s/n)");
                    
                    scanf(" %c", &salvar);

                    if(salvar == 's' || salvar == 'S')
                    {
                        char novoArquivo[200];

                        gerarNomeAlgoritmo(path, "insert_sort", novoArquivo);
                        salvarArquivo(novoArquivo, numeros, tam);
                    }
                }

                if(subopc == 2)
                {
                    BubbleSort(numeros, tam);
                    printf("Deseja salvar arquivo ordenado? (s/n)");
                            
                    scanf(" %c", &salvar);

                    if(salvar == 's' || salvar == 'S')
                    {
                        char novoArquivo[200];

                        gerarNomeAlgoritmo(path, "bubble_sort", novoArquivo);
                        salvarArquivo(novoArquivo, numeros, tam);
                    }
                }

                if(subopc == 3)
                { 
                    SelectionSort(numeros, tam);
                    printf("Deseja salvar arquivo ordenado? (s/n)");
                    
                    scanf(" %c", &salvar);

                    if(salvar == 's' || salvar == 'S')
                    {
                        char novoArquivo[200];

                        gerarNomeAlgoritmo(path, "selection_sort", novoArquivo);
                        salvarArquivo(novoArquivo, numeros, tam);
                    }
                }

                if(subopc == 4)
                { 
                    MergeSort(numeros, 0, tam-1);
                    
                    printf("Deseja salvar arquivo ordenado? (s/n)");
                    
                    scanf(" %c", &salvar);

                    if(salvar == 's' || salvar == 'S')
                    {
                        char novoArquivo[200];

                        gerarNomeAlgoritmo(path, "merge_sort", novoArquivo);
                        salvarArquivo(novoArquivo, numeros, tam);
                    }
                }
                if(subopc == 5)
                { 
                    QuickSort(numeros, 0, tam-1);
                    printf("Deseja salvar arquivo ordenado? (s/n)");
                    
                    scanf(" %c", &salvar);

                    if(salvar == 's' || salvar == 'S')
                    {
                        char novoArquivo[200];

                        gerarNomeAlgoritmo(path, "quick_sort", novoArquivo);
                        salvarArquivo(novoArquivo, numeros, tam);
                    }
                }
                if(subopc == 6)
                { 
                    CountingSort(numeros, tam);
                    printf("Deseja salvar arquivo ordenado? (s/n)");
                            
                    scanf(" %c", &salvar);

                    if(salvar == 's' || salvar == 'S')
                    {
                        char novoArquivo[200];

                        gerarNomeAlgoritmo(path, "couting_sort", novoArquivo);
                        salvarArquivo(novoArquivo, numeros, tam);
                    }

                }
            }

            break;

        // GERAÇÃO DO LOG
        case 4:

            if (!opc3)
            {
                printf("Nenhum algoritmo executado ainda.\n");
            }
            else
            {
                printf("Gerando relatorio...\n");

                gerarLog(algoritmo, med);

                printf("Log gerado com sucesso.\n");
            }

            break;

        // ENCERRAMENTO DO PROGRAMA
        case 5:

            free(numeros);

            printf("Encerrando programa...\n");

            sair = true;

            break;

        default:
            printf("Opcao inexistente.\n");
        }

    } while(!sair);

    return 0;
}