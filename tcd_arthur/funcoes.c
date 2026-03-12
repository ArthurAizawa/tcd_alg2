#include "funcoes.h"
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

bool carregarArquivo(char *nome, int **vetor, int *qtd)
{
    FILE *p = fopen(nome, "r");

    if(p == NULL)
    {
        printf("Erro ao abrir o arquivo.\n");
        return false;
    }

    int tamanho = 4;
    *qtd = 0;

    *vetor = malloc(tamanho * sizeof(int));

    if(*vetor == NULL)
    {
        printf("Erro de memoria\n");
        fclose(p);
        return false;
    }

    int num;

    while(fscanf(p, "%d", &num) == 1)
    {
        if(*qtd >= tamanho)
        {
            tamanho *= 2;

            int *temp = realloc(*vetor, tamanho * sizeof(int));

            if(temp == NULL)
            {
                printf("Memoria insuficiente\n");
                free(*vetor);
                fclose(p);
                return false;
            }

            *vetor = temp;
        }

        (*vetor)[*qtd] = num;
        (*qtd)++;
    }

    fclose(p);
    return true;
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


void gerarLog(char algoritmo[], double tempo)
{
    FILE *log = fopen("log.txt", "a");

    if(log == NULL)
    {
        printf("Erro ao abrir log\n");
        return;
    }

    fprintf(log, "Algoritmo: %s\n", algoritmo);
    fprintf(log, "Tempo medio (100 execucoes): %.6f ms\n", tempo);
    fprintf(log, "--------------------------------\n");

    fclose(log);
}

void BubbleSort(int vet[], int n)
{
    for(int i = 0; i < n-1; i++)
    {
        bool trocaFeita = false;

        for(int j = 0; j < n-1-i; j++)
        {
            if(vet[j] > vet[j+1])
            {
                troca(&vet[j], &vet[j+1]);
                trocaFeita = true;
            }
        }

        if(!trocaFeita)
        {
            break;
        }
    }
}


void InsertSort(int vet[], int n)
{
    for(int i = 1; i < n; i++)
    {
        int key = vet[i];
        int j = i - 1;

        while(j >= 0 && vet[j] > key)
        {
            vet[j+1] = vet[j];
            j--;
        }

        vet[j+1] = key;
    }
}


void SelectionSort(int vet[], int n)
{
    for(int i = 0; i < n-1; i++)
    {
        int menor = i;

        for(int j = i+1; j < n; j++)
        {
            if(vet[j] < vet[menor])
            {
                menor = j;
            }
        }

        if(menor != i)
        {
            troca(&vet[i], &vet[menor]);
        }
    }
}

void MergeSort(int vet[], int inicio, int fim)
{
    if(inicio < fim)
    {
        int meio = (inicio + fim) / 2;

        MergeSort(vet, inicio, meio);
        MergeSort(vet, meio+1, fim);

        Merge(vet, inicio, meio, fim);
    }
}


void Merge(int vet[], int inicio, int meio, int fim)
{
    // Variáveis de controle (índices)
    int i = inicio;   // 'i' percorre a primeira metade do vetor (de inicio até meio)
    int j = meio + 1; // 'j' percorre a segunda metade do vetor (de meio+1 até fim)
    int k = 0;        // 'k' percorre o vetor auxiliar

    // Calcula o tamanho total necessário para o vetor auxiliar
    int tam = fim - inicio + 1;

    // Aloca memória dinamicamente para o vetor auxiliar
    int *aux = malloc(tam * sizeof(int));

    // Compara os elementos das duas metades e coloca o menor no vetor auxiliar
    // O laço continua enquanto houver elementos  ambas as metades
    while (i <= meio && j <= fim)
    {
        if (vet[i] <= vet[j])
            aux[k++] = vet[i++]; // Se o elemento da 1ª metade for menor ou igual, ele vai pro auxiliar
        else
            aux[k++] = vet[j++]; // Caso contrário, o elemento da 2ª metade vai pro auxiliar
    }

    // Se a primeira metade ainda tiver elementos sobrando (a segunda metade já acabou),
    // copia todos os elementos restantes para o vetor auxiliar

    while (i <= meio)
        aux[k++] = vet[i++];

    // Se a segunda metade ainda tiver elementos sobrando (a primeira já acabou),
    // copia todos os elementos restantes para o vetor auxiliar    

    while (j <= fim)
        aux[k++] = vet[j++];

    // Copia os elementos que agora estão ordenados no vetor auxiliar 
    // de volta para o vetor original, nas suas respectivas posições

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
    int esq, dir, pivo;
    int meio = (inicio + fim) / 2;

    // mediana de 3
    if(vet[inicio] > vet[meio])
        troca(&vet[inicio], &vet[meio]);

    if(vet[inicio] > vet[fim])
        troca(&vet[inicio], &vet[fim]);

    if(vet[meio] > vet[fim])
        troca(&vet[meio], &vet[fim]);

    // coloca a mediana como pivô
    troca(&vet[inicio], &vet[meio]);

    pivo = vet[inicio];

    esq = inicio + 1;
    dir = fim;

    while(esq <= dir)
    {
        while(esq <= fim && vet[esq] <= pivo)
            esq++;

        while(vet[dir] > pivo)
            dir--;

        if(esq < dir)
            troca(&vet[esq], &vet[dir]);
    }

    vet[inicio] = vet[dir];
    vet[dir] = pivo;

    return dir;
}


void introSort(int vet[], int inicio, int fim)
{
    // percorre o vetor começando do segundo elemento da partição
    // porque o primeiro elemento sozinho já está "ordenado"
    for(int i = inicio + 1; i <= fim; i++)
    {
        // guarda o valor atual que será inserido na posição correta
        int key = vet[i];

        // j começa no elemento anterior ao atual
        int j = i - 1;

        // enquanto j ainda está dentro da partição
        // e o valor na posição j for maior que o valor a ser inserido
        while(j >= inicio && vet[j] > key)
        {
            // desloca o elemento para a direita
            vet[j + 1] = vet[j];

            // move j uma posição para trás
            j--;
        }

        // coloca o valor guardado (key) na posição correta
        vet[j + 1] = key;
    }
}

void heapify(int vet[], int n, int i, int offset)
{
    // Assume inicialmente que o maior elemento é o próprio nó atual
    int maior = i;

    // Calcula a posição do filho esquerdo no heap
    int left = 2*i + 1;

    // Calcula a posição do filho direito no heap
    int right = 2*i + 2;

    // Verifica se o filho esquerdo existe dentro do heap (left < n)
    // e se o valor dele é maior que o valor do nó atual
    if(left < n && vet[offset + left] > vet[offset + maior])
        maior = left;

    // Verifica se o filho direito existe dentro do heap
    // e se ele é maior que o maior valor encontrado até agora
    if(right < n && vet[offset + right] > vet[offset + maior])
        maior = right;

    // Se o maior elemento não for o nó atual,
    // significa que a propriedade de heap foi violada
    if(maior != i)
    {
        // Troca o elemento atual com o maior filho
        troca(&vet[offset + i], &vet[offset + maior]);

        // Chama heapify novamente para garantir que
        // a subárvore abaixo continue obedecendo a propriedade de heap
        heapify(vet, n, maior, offset);
    }
}

void HeapSortRange(int vet[], int inicio, int fim)
{
    // calcula quantos elementos existem na parte do vetor
    int n = fim - inicio + 1;

    // PRIMEIRA ETAPA: construir o heap máximo
    // começamos do último nó que tem filhos
    // n/2 - 1 é o último nó interno da árvore
    for(int i = n/2 -1; i >= 0; i--)
        heapify(vet, n, i, inicio);

    // SEGUNDA ETAPA: ordenar o vetor
    // move o maior elemento (raiz do heap) para o final
    for(int i = n-1; i > 0; i--)
    {
        // troca o primeiro elemento do heap (maior valor)
        // com o último elemento da parte ainda não ordenada
        troca(&vet[inicio], &vet[inicio + i]);

        // reorganiza o heap ignorando o último elemento
        // (que já está na posição correta)
        heapify(vet, i, 0, inicio);
    }
}

void troca(int *a, int *b)
{
    int aux;
    aux = *a;
    *a = *b;  
    *b = aux;
}