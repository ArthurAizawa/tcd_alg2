#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main()
{
    FILE *fp;
    char string[100];
    int i;
    fp = fopen("arquivos_de_teste/crescente_1000.txt", "r");
    if(fp == NULL)
    {
        printf("Erro na leitura do arquivo ");
        system("pause");
        exit(1);
    }
    /*
    printf("Entre com a string a ser gravada no arquivo txt: ");
    gets(string);
    //grava a string, passando caractere por caractere
    for(i = 0; i < strlen(string); i++)
    {
        fputc(string[i], fp );
    }
    */
    fclose(fp);
}