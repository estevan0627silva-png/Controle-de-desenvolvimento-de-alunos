#include <stdio.h>
#include <stdlib.h>
#include "util.h"
#include "matricula.h"
#include <string.h>

static const char *categoria_ibjjf(int idade)
{
    if (idade < 7)
        return "Mirim (4-6 anos)";
    if (idade >= 7 && idade <= 9)
        return "Fraldinha (7-9 anos)";
    if (idade >= 10 && idade <= 12)
        return "Infantil (10-12 anos)";
    if (idade >= 13 && idade <= 15)
        return "Infanto-Juvenil (13-15 anos)";
    if (idade >= 16 && idade <= 17)
        return "Juvenil (16-17 anos)";
    if (idade >= 18 && idade <= 29)
        return "Adulto (18-29 anos)";
    if (idade >= 30 && idade <= 35)
        return "Master 1 (30-35 anos)";
    if (idade >= 36 && idade <= 40)
        return "Master 2 (36-40 anos)";
    if (idade >= 41 && idade <= 45)
        return "Master 3 (41-45 anos)";
    if (idade >= 46 && idade <= 50)
        return "Master 4 (46-50 anos)";
    if (idade >= 51 && idade <= 55)
        return "Master 5 (51-55 anos)";
    if (idade >= 56 && idade <= 60)
        return "Master 6 (56-60 anos)";
    if (idade >= 61)
        return "Master 7+ (61+ anos)";

    return "Fora das categorias (<4 anos)";
}

void inscrever_atleta()
{

    FILE *file = fopen("Inscritos.txt", "ab");

    if (file == NULL)
    {
        printf("ERRO AO CARREGAR ARQUIVO!");
        pausar();
        return;
    }

    Inscricao inscrito = {0};

    inscrito.id = gerar_id();
    limpar_tela();
    printf("\nInscricao N-%02d", inscrito.id);

    printf("\nNome do Atleta: ");
    scanf(" %49[^\n]", inscrito.nome);
    limpar_buffer();

    printf("\nIdade do Atleta: ");
    scanf("%d", &inscrito.idade);
    limpar_buffer();

    fwrite(&inscrito, sizeof(inscrito), 1, file);
    fclose(file);

    printf("\nAtleta inscrito na categoria: %s\n", categoria_ibjjf(inscrito.idade));
    pausar();
}

void listar_inscricoes()
{
    FILE *file = fopen("Inscritos.txt", "rb");
    if (file == NULL)
    {
        printf("Nenhuma inscricao encontrada (arquivo inexistente).\n");
    }

    else
    {

        Inscricao inscrito;
        limpar_tela();
        while (fread(&inscrito, sizeof(inscrito), 1, file) == 1)
        {

            printf("\n%s", inscrito.nome);
            printf("\nInscricao N-%02d ", inscrito.id);
            printf("\nIdade:%02d", inscrito.idade);
            printf("\n\n");
        }

        fclose(file);
    }

    pausar();
}

int gerar_id()
{
    FILE *file = fopen("Inscritos.txt", "rb");
    if (file == NULL)
    {
        printf("Nenhuma inscricao encontrada (arquivo inexistente).\n");
        return 1;
    }

    Inscricao inscritos;
    int maior_id = 0;

    while (fread(&inscritos, sizeof(inscritos), 1, file) == 1)
    {
        if (inscritos.id > maior_id)
        {
            maior_id = inscritos.id;
        }
    }
    fclose(file);
    return maior_id + 1;
}

void listar_categorias()
{

    const char *categorias[] = {
        "Mirim (4-6 anos)",
        "Fraldinha (7-9 anos)",
        "Infantil (10-12 anos)",
        "Infanto-Juvenil (13-15 anos)",
        "Juvenil (16-17 anos)",
        "Adulto (18-29 anos)",
        "Master 1 (30-35 anos)",
        "Master 2 (36-40 anos)",
        "Master 3 (41-45 anos)",
        "Master 4 (46-50 anos)",
        "Master 5 (51-55 anos)",
        "Master 6 (56-60 anos)",
        "Master 7+ (61+ anos)",
        "Fora das categorias (<4 anos)"};
    int total_categorias = sizeof(categorias) / sizeof(categorias[0]);

    FILE *file = fopen("Inscritos.txt", "rb");
    if (file == NULL)
    {
        printf("Nenhuma inscricao encontrada (arquivo inexistente).\n");
        pausar();
        return;
    }

    limpar_tela();
    printf("=== INSCRITOS POR CATEGORIA ===\n\n");

    for (int i = 0; i < total_categorias; i++)
    {

        Inscricao inscrito;
        int encontrou = 0;
        printf("\n\n==%s==", categorias[i]);
        rewind(file);

        while (fread(&inscrito, sizeof(inscrito), 1, file) == 1)
        {
            if (strcmp(categoria_ibjjf(inscrito.idade), categorias[i]) == 0)
            {
                printf("\n");
                printf("\nNome:%s", inscrito.nome);
                printf("\nInscricao N-%02d", inscrito.id);
                printf("\nIdade:%d", inscrito.idade);
                encontrou = 1;
            }
        }
        if (encontrou == 0)
            printf("\n\nNenhum inscrito nesta categoria.\n");
    }
    fclose(file);
    pausar();
}

void editar_inscricao()
{
    int encontrado = 0;
    int procurado;
    Inscricao inscrito;
    FILE *file;
    limpar_tela();
    file = fopen("Inscritos.txt", "r+b");

    if(file == NULL){
        printf("Nenhuma inscricao encontrada (arquivo inexistente).\n");
        pausar();
        return;
    }
        
    

    printf("\nInsira o ID a ser editado:");
    scanf("%d", &procurado);

    limpar_buffer();
    while (fread(&inscrito, sizeof(inscrito), 1, file) == 1)
    {
        if (inscrito.id == procurado)
        {   encontrado = 1;
            printf("\nInscricao N-%02d", inscrito.id);

            printf("\nNome do Atleta: ");
            scanf(" %49[^\n]", inscrito.nome);
            limpar_buffer();

            printf("\nIdade do Atleta: ");
            scanf("%d", &inscrito.idade);
            limpar_buffer();

            fseek(file, -(long)sizeof(Inscricao), SEEK_CUR);
            fwrite(&inscrito, sizeof(inscrito), 1, file);
            
            printf("\nAtleta inscrito na categoria: %s\n", categoria_ibjjf(inscrito.idade));
            break;
        }
       
            
    }
    
        if (encontrado == 0)
        {
             printf("\nInscrito com ID %d nao encontrado.\n", procurado);
        }
        
       
           
      
    
    fclose(file);
    pausar();
}