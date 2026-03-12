#include <stdbool.h>
bool carregarArquivo(char *nome, int **vetor, int *qtd);
void salvarArquivo(char path[], int vet[], int n);
void gerarNomeAlgoritmo(char entrada[], char algoritmo[], char saida[]);
int buscaLinear(int vet[], int n, int x);
int buscaBinaria(int vet[], int n, int x);
void BubbleSort(int vet[], int n);
void InsertSort (int vet[], int n);
void SelectionSort(int vet[], int n);
void MergeSort(int vet[], int inicio, int fim);
void Merge(int vet[], int inicio, int meio, int fim);
void QuickSort(int vet[], int inicio, int fim);
int Particiona(int vet[], int inicio, int fim);
void introSort(int vet[], int inicio, int fim);
void HeapSortRange(int vet[], int inicio, int fim);
void heapify(int vet[], int n, int i, int offset);
void troca(int *a, int *b);
void gerarLog(char algoritmo[], double tempoMedio);