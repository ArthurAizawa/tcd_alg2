#include "funcoes.h"
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>


bool carregarArquivo(char path[], int **vetor, int *qtd)
{
    FILE *p;
    p = fopen(path, "r");
    if(p == NULL)
    {
        printf("Erro na leitura do arquivo ");
        return false;
    }

    int capacidade = 16;
    *qtd = 0;

    *vetor = malloc(capacidade * sizeof(int));

    if(*vetor == NULL)
    {
        printf("Erro de memoria\n");
        fclose(p);
        return false;
    }

    char buffer[65536];
    size_t lidos;

    int numero = 0;
    int lendo = 0;
    int sinal = 1;

    while((lidos = fread(buffer, 1, sizeof(buffer), p)) > 0)
    {
        char *ptr = buffer;
        char *end = buffer + lidos;

        while(ptr < end)
        {
            char c = *ptr++;

            if(c == '-')
            {
                sinal = -1;
            }
            else if(c >= '0' && c <= '9') 
            {
                numero = numero * 10 + (c - '0');
                lendo = 1;
            }
            else
            {
                if(lendo)
                {
                    numero *= sinal;

                    if(*qtd >= capacidade)
                    {
                        capacidade *= 2;

                        int *temp = realloc(*vetor, capacidade * sizeof(int));

                        if(temp == NULL)
                        {
                            printf("Memoria insuficiente\n");
                            free(*vetor);
                            fclose(p);
                            return false;
                        }

                        *vetor = temp;
                    }

                    (*vetor)[(*qtd)++] = numero; 

                    numero = 0;
                    sinal = 1;
                    lendo = 0;
                }
            }
        }
    }

        if(lendo)
        {
            numero *= sinal;

            if(*qtd >= capacidade)
            {
                capacidade *= 2;

                int *temp = realloc(*vetor, capacidade * sizeof(int));

                if(temp == NULL)
                {
                    free(*vetor);
                    fclose(p);
                    return false;
                }

                *vetor = temp;
            }

            (*vetor)[(*qtd)++] = numero;
        }

        fclose(p);

        return true;
    }

void salvarArquivo(char path[], int vet[], int n)
{
    FILE *p;
    p = fopen(path, "w");
    if(p == NULL)
    {
        printf("Erro ao criar arquivo!\n");
        return;
   }

    for(int i = 0; i < n; i++)
    {
        fprintf(p, " %d", vet[i]);
    }
    fclose(p);
    printf("Arquivo salvo com sucesso!\n");
}

void gerarNomeAlgoritmo(char entrada[], char algoritmo[], char saida[])
{
    //copia a string de saida para a entrada
    strcpy(saida, entrada);

    //verifica se a palavra da saida existe o ".txt"
    char *p = strstr(saida, ".txt");

    if(p != NULL)
    {
        *p = '\0'; // remove .txt
    }

    //concatendando a string
    strcat(saida, "_");
    strcat(saida, algoritmo);
    strcat(saida, ".txt");
}

int buscaLinear(int vet[], int n, int x)
{
    for(int i = 0; i < n; i++)
    {
        if(vet[i] == x)
        {
            return x;
        }
    }
    return 0;
}
    

    int buscaBinaria(int vet[], int n, int x)
    {
        int i = 0, j = n-1;
        int meio;
        while(i <= j)
        {
            meio = (i+j)/2;
            if( x == vet[meio]){
                return meio;
            }
            if(x > vet[meio]){
                i = meio + 1;
            }

            if(x < vet[meio]){
                j = meio -1;
            }

    }

    return 0;
}

/*void gerarRelatorio()
{
   
}*/

void BubbleSort(int vet[], int n)
{
    int i, j;

    for(i = 0; i < n-1; i++)
    {
        bool troca = false;

        for(j = 0; j < (n-1) - i; j++)
        {
            if (vet[j] > vet[j + 1])
            {
                int temp = vet[j];

                vet[j] = vet[j + 1];
                vet[j + 1] = temp; 

                troca = true;
            }
            
           
        }

        // se não houve troca, rompe o laço
        if (!troca)
        {
            break;
        }
    }
     for (int i = 0; i < n; i++)
     {
      printf("%d, ", vet[i]);
     }
}

void InsertSort (int vet[], int n)
{
    int i, key, j;

    for (i = 0; i < n-1; i++)
    {
        // novo elemento a ser inserido
        key = vet[i];

        j = i - 1;

        // elementos maiores que a key vão ser movidos para direita
        while(j >= 0 && vet[j] > key)
        {
            vet[j + 1] = vet[j];
            j = j - 1;  
        }

        // a key será colocada na posição certa
        vet[j + 1] = key;
    }
    for (int i = 0; i < n; i++)
    {
        printf("%d, ", vet[i]);
    }
    
}

void SelectionSort(int vet[], int n)
{
    int i, j, menor;

    for (i = 0; i < n - 1; i++)
    {
        menor = i;

        for (j = i + 1; j < n; j++)
        {
            if (vet[j] < vet[menor])
            {
                menor = j;
            }
        }

        if (menor != i)
        {
            troca(&vet[i], &vet[menor]);
        }
    }

    for (i = 0; i < n; i++)
    {
        printf("%d ", vet[i]);
    }

    printf("\n");

}

void MergeSort(int vet[], int inicio, int fim)
{
    if (inicio < fim)
    {
        int meio = (inicio + fim) / 2;

        MergeSort(vet, inicio, meio);
        MergeSort(vet, meio + 1, fim);

        Merge(vet, inicio, meio, fim);
    }
}


void Merge(int vet[], int inicio, int meio, int fim)
{
    int i = inicio;
    int j = meio + 1;
    int k = 0;

    int tam = fim - inicio + 1;

    int *aux = malloc(tam * sizeof(int));

    while (i <= meio && j <= fim)
    {
        if (vet[i] <= vet[j])
            aux[k++] = vet[i++];
        else
            aux[k++] = vet[j++];
    }

    while (i <= meio)
        aux[k++] = vet[i++];

    while (j <= fim)
        aux[k++] = vet[j++];

    for (i = inicio, k = 0; i <= fim; i++, k++)
        vet[i] = aux[k];

    free(aux);
}

void QuickSort(int vet[], int inicio, int fim)
{
    // sleciona o pivo e retorna a função quickc
    int pivo;
    if (fim < inicio)
    {
        pivo = Particiona(vet, inicio, fim);
        QuickSort(vet, inicio, pivo -1);
        QuickSort(vet, pivo+1, fim );        
    }
}

int Particiona(int vet[], int inicio, int fim)
{
    int esq, dir, pivo, aux;
    esq = inicio;
    dir = fim;
    pivo = vet[inicio];
    
    while (esq < dir)
    {
        // esq anda para a direita
        while(esq <= fim && vet[esq] <= pivo)
        {
            esq++;
        }

        // dir retrocede a posicao para esquerda
        while(dir > inicio && vet[dir] > pivo)
        {
            dir--;
        }

        // troca o elemento da esquerda com o elemento da direita
        if (esq < dir)
        {
            troca(&vet[esq], &vet[dir]);
        }
    }

    vet[inicio] = vet[dir];
    vet[dir] = pivo;
    return dir;
}

void troca(int *a, int *b)
{
    int aux;
    aux = *a;
    *a = *b;  
    *b = aux;
}