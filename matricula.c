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

int carregar_inscricoes(Inscricao inscritos[])
{
    int qtd = 0;
    FILE *file = fopen("Inscritos.txt", "rb");
    if (file == NULL)
    {
        return 0;
    }

    while (qtd < MAX_INSCRITOS && fread(&inscritos[qtd], sizeof(Inscricao), 1, file) == 1)
    {
        qtd++;
    }

    fclose(file);
    return qtd;
}

void salvar_inscricoes(Inscricao inscritos[], int qtd)
{
    FILE *file = fopen("Inscritos.txt", "wb");
    if (file == NULL)
    {
        printf("ERRO AO SALVAR ARQUIVO!\n");
        pausar();
        return;
    }

    if (qtd > 0)
    {
        fwrite(inscritos, sizeof(Inscricao), qtd, file);
    }

    fclose(file);
}

int gerar_id(Inscricao inscritos[], int qtd)
{
    int maior_id = 0;

    for (int i = 0; i < qtd; i++)
    {
        if (inscritos[i].id > maior_id)
        {
            maior_id = inscritos[i].id;
        }
    }

    return maior_id + 1;
}

void inscrever_atleta(Inscricao inscritos[], int *qtd)
{
    limpar_tela();

    if (*qtd >= MAX_INSCRITOS)
    {
        printf("Limite maximo de inscritos (%d) atingido!\n", MAX_INSCRITOS);
        pausar();
        return;
    }

    Inscricao novo = {0};
    novo.id = gerar_id(inscritos, *qtd);

    printf("\nInscricao N-%02d", novo.id);

    printf("\nNome do Atleta: ");
    scanf(" %49[^\n]", novo.nome);
    limpar_buffer();

    printf("\nIdade do Atleta: ");
    while (scanf("%d", &novo.idade) != 1)
    {
        limpar_buffer();
        printf("Idade invalida. Digite um numero: ");
    }
    limpar_buffer();

    inscritos[*qtd] = novo;
    (*qtd)++;
    salvar_inscricoes(inscritos, *qtd);

    printf("\nAtleta inscrito na categoria: %s\n", categoria_ibjjf(novo.idade));
    pausar();
}

void listar_inscricoes(Inscricao inscritos[], int qtd)
{
    limpar_tela();

    if (qtd == 0)
    {
        printf("Nenhuma inscricao encontrada.\n");
        pausar();
        return;
    }

    for (int i = 0; i < qtd; i++)
    {
        printf("\n%s", inscritos[i].nome);
        printf("\nInscricao N-%02d", inscritos[i].id);
        printf("\nIdade: %02d", inscritos[i].idade);
        printf("\n");
    }

    pausar();
}

void listar_categorias(Inscricao inscritos[], int qtd)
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

    limpar_tela();

    if (qtd == 0)
    {
        printf("Nenhuma inscricao encontrada.\n");
        pausar();
        return;
    }

    printf("=== INSCRITOS POR CATEGORIA ===\n\n");

    for (int i = 0; i < total_categorias; i++)
    {
        int encontrou = 0;
        printf("\n\n== %s ==", categorias[i]);

        for (int j = 0; j < qtd; j++)
        {
            if (strcmp(categoria_ibjjf(inscritos[j].idade), categorias[i]) == 0)
            {
                printf("\n");
                printf("\nNome: %s", inscritos[j].nome);
                printf("\nInscricao N-%02d", inscritos[j].id);
                printf("\nIdade: %d", inscritos[j].idade);
                encontrou = 1;
            }
        }

        if (encontrou == 0)
        {
            printf("\nNenhum inscrito nesta categoria.\n");
        }
    }

    pausar();
}

void editar_inscricao_por_id(Inscricao inscritos[], int qtd, int id_procurado)
{
    int encontrado = 0;

    for (int i = 0; i < qtd; i++)
    {
        if (inscritos[i].id == id_procurado)
        {
            encontrado = 1;
            printf("\nInscricao N-%02d", inscritos[i].id);

            printf("\nNome do Atleta: ");
            scanf(" %49[^\n]", inscritos[i].nome);
            limpar_buffer();

            printf("\nIdade do Atleta: ");
            while (scanf("%d", &inscritos[i].idade) != 1)
            {
                limpar_buffer();
                printf("Idade invalida. Digite um numero: ");
            }
            limpar_buffer();

            salvar_inscricoes(inscritos, qtd);
            printf("\nAtleta atualizado na categoria: %s\n", categoria_ibjjf(inscritos[i].idade));
            break;
        }
    }

    if (encontrado == 0)
    {
        printf("\nInscrito com ID %d nao encontrado.\n", id_procurado);
    }

    pausar();
}

void excluir_inscricao_por_id(Inscricao inscritos[], int *qtd, int id_procurado)
{
    int encontrado = 0;

    for (int i = 0; i < *qtd; i++)
    {
        if (inscritos[i].id == id_procurado)
        {
            encontrado = 1;
            for (int j = i; j < *qtd - 1; j++)
            {
                inscritos[j] = inscritos[j + 1];
            }
            (*qtd)--;
            salvar_inscricoes(inscritos, *qtd);
            printf("\nInscrito N-%02d excluido com sucesso!\n", id_procurado);
            break;
        }
    }

    if (encontrado == 0)
    {
        printf("\nInscrito com ID %d nao encontrado.\n", id_procurado);
    }

    pausar();
}