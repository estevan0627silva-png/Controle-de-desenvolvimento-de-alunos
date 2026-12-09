#include "util.h"
#include <stdio.h>
#include <string.h>
#include "pagamento.h"
#include "matricula.h"

float calcular_valor_inscricao(int idade)
{
    if (idade >= 18)
    {
        return 100.0f;
    }
    return 50.0f;
}

int carregar_pagamentos(Pagamento pagamentos[])
{
    int qtd = 0;
    FILE *file = fopen("Pagamentos.txt", "rb");
    if (file == NULL)
    {
        return 0;
    }

    while (qtd < MAX_INSCRITOS && fread(&pagamentos[qtd], sizeof(Pagamento), 1, file) == 1)
    {
        qtd++;
    }

    fclose(file);
    return qtd;
}

void salvar_pagamentos(Pagamento pagamentos[], int qtd)
{
    FILE *file = fopen("Pagamentos.txt", "wb");
    if (file == NULL)
    {
        printf("ERRO AO SALVAR ARQUIVO DE PAGAMENTOS!\n");
        pausar();
        return;
    }

    if (qtd > 0)
    {
        fwrite(pagamentos, sizeof(Pagamento), qtd, file);
    }

    fclose(file);
}

void sincronizar_pagamentos(Inscricao inscricoes[], int qtd_insc, Pagamento pagamentos[], int *qtd_pag)
{
    /* Remove pagamentos de inscritos que nao existem mais */
    for (int i = 0; i < *qtd_pag; )
    {
        int existe = 0;
        for (int j = 0; j < qtd_insc; j++)
        {
            if (pagamentos[i].pagador.id == inscricoes[j].id)
            {
                existe = 1;
                break;
            }
        }

        if (existe == 0)
        {
            for (int k = i; k < *qtd_pag - 1; k++)
            {
                pagamentos[k] = pagamentos[k + 1];
            }
            (*qtd_pag)--;
        }
        else
        {
            i++;
        }
    }

    /* Atualiza dados dos existentes ou cria pendente para novos inscritos */
    for (int i = 0; i < qtd_insc; i++)
    {
        int encontrado = 0;
        for (int j = 0; j < *qtd_pag; j++)
        {
            if (pagamentos[j].pagador.id == inscricoes[i].id)
            {
                pagamentos[j].pagador = inscricoes[i];
                if (pagamentos[j].situacao == 0)
                {
                    pagamentos[j].valor = calcular_valor_inscricao(inscricoes[i].idade);
                }
                encontrado = 1;
                break;
            }
        }

        if (encontrado == 0 && *qtd_pag < MAX_INSCRITOS)
        {
            pagamentos[*qtd_pag].pagador = inscricoes[i];
            pagamentos[*qtd_pag].valor = calcular_valor_inscricao(inscricoes[i].idade);
            pagamentos[*qtd_pag].situacao = 0;
            (*qtd_pag)++;
        }
    }

    salvar_pagamentos(pagamentos, *qtd_pag);
}

void listar_Pagamentos(Pagamento pagamentos[], int qtd)
{
    limpar_tela();

    if (qtd == 0)
    {
        printf("Nenhum pagamento encontrado.\n");
        pausar();
        return;
    }

    for (int i = 0; i < qtd; i++)
    {
        printf("\n%s", pagamentos[i].pagador.nome);
        printf("\nInscricao N-%02d", pagamentos[i].pagador.id);
        printf("\nIdade: %02d", pagamentos[i].pagador.idade);
        printf("\nValor de inscricao: R$%.2f", pagamentos[i].valor);
        if (pagamentos[i].situacao == 1)
        {
            printf("\nSituacao de debito: Pago");
        }
        else
        {
            printf("\nSituacao de debito: Pendente");
        }
        printf("\n");
    }
    pausar();
}

void manipular_inscricoes(Inscricao inscritos[], int *qtd_insc, Pagamento pagamentos[], int *qtd_pag)
{
    limpar_tela();

    char senha[20];
    printf("Digite a senha de administrador: ");
    scanf(" %19[^\n]", senha);
    limpar_buffer();

    if (strcmp(senha, "ADM123") != 0)
    {
        printf("\nSenha incorreta!\n");
        pausar();
        return;
    }

    if (*qtd_insc == 0)
    {
        printf("\nNenhuma inscricao encontrada.\n");
        pausar();
        return;
    }

    int id_procurado;
    printf("\nInsira o ID do inscrito: ");
    if (scanf("%d", &id_procurado) != 1)
    {
        limpar_buffer();
        printf("\nID invalido!\n");
        pausar();
        return;
    }
    limpar_buffer();

    int id_encontrado = -1;
    for (int i = 0; i < *qtd_insc; i++)
    {
        if (inscritos[i].id == id_procurado)
        {
            id_encontrado = i;
            break;
        }
    }

    if (id_encontrado == -1)
    {
        printf("\nInscrito com ID %d nao encontrado.\n", id_procurado);
        pausar();
        return;
    }

    int id_encontrado_pag = -1;
    for (int i = 0; i < *qtd_pag; i++)
    {
        if (pagamentos[i].pagador.id == id_procurado)
        {
            id_encontrado_pag = i;
            break;
        }
    }

    limpar_tela();
    printf("=== DADOS DO INSCRITO ===\n");
    printf("Nome: %s\n", inscritos[id_encontrado].nome);
    printf("Inscricao N-%02d\n", inscritos[id_encontrado].id);
    printf("Idade: %d\n", inscritos[id_encontrado].idade);
    if (id_encontrado_pag != -1)
    {
        printf("Valor: R$%.2f\n", pagamentos[id_encontrado_pag].valor);
        if (pagamentos[id_encontrado_pag].situacao == 1)
        {
            printf("Situacao: Pago\n");
        }
        else
        {
            printf("Situacao: Pendente\n");
        }
    }

    int opcao = -1;
    printf("\n1 - Excluir inscrito\n");
    printf("2 - Editar inscrito\n");
    printf("3 - Editar situacao de pagamento\n");
    printf("0 - Voltar\n");
    printf("Opcao: ");

    if (scanf("%d", &opcao) != 1)
    {
        opcao = -1;
    }
    limpar_buffer();

    switch (opcao)
    {
    case 1:
        excluir_inscricao_por_id(inscritos, qtd_insc, id_procurado);
        sincronizar_pagamentos(inscritos, *qtd_insc, pagamentos, qtd_pag);
        break;

    case 2:
        editar_inscricao_por_id(inscritos, *qtd_insc, id_procurado);
        sincronizar_pagamentos(inscritos, *qtd_insc, pagamentos, qtd_pag);
        break;

    case 3:
        if (id_encontrado_pag == -1)
        {
            printf("\nPagamento nao encontrado para este inscrito.\n");
            pausar();
        }
        else
        {
            int nova_situacao = -1;
            printf("\n1 - Pago\n");
            printf("2 - Pendente\n");
            printf("Nova situacao: ");

            if (scanf("%d", &nova_situacao) != 1)
            {
                nova_situacao = -1;
            }
            limpar_buffer();

            if (nova_situacao == 1)
            {
                pagamentos[id_encontrado_pag].situacao = 1;
                salvar_pagamentos(pagamentos, *qtd_pag);
                printf("\nSituacao alterada para: Pago!\n");
            }
            else if (nova_situacao == 2)
            {
                pagamentos[id_encontrado_pag].situacao = 0;
                salvar_pagamentos(pagamentos, *qtd_pag);
                printf("\nSituacao alterada para: Pendente!\n");
            }
            else
            {
                printf("\nOpcao invalida!\n");
            }
            pausar();
        }
        break;

    case 0:
        break;

    default:
        printf("\nOpcao invalida!\n");
        pausar();
        break;
    }
}
