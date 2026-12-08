#include <stdio.h>
#include <string.h>
#include "util.h"
#include "matricula.h"
#include "pagamento.h"

int main()
{
    Inscricao inscritos[MAX_INSCRITOS];
    Pagamento pagamentos[MAX_INSCRITOS] = {0};
    
    
    int qtd_inscritos = carregar_inscricoes(inscritos);
    int opcao = -1;
    carregar_pagamentos(inscritos, pagamentos, qtd_inscritos);

    

    do
    {
        limpar_tela();
        printf("Inscritos carregados: %d/%d\n\n", qtd_inscritos, MAX_INSCRITOS);
        printf("1 - Inscrever Atleta\n");
        printf("2 - Listar Inscritos\n");
        printf("3 - Listar Categorias\n");
        printf("4 - Editar Inscricao\n");
        printf("5 - Listar pagamentos\n");
        printf("0 - Fechar\n");
        printf("Opcao: ");

        if (scanf("%d", &opcao) != 1)
        {
            opcao = -1;
        }
        limpar_buffer();

        switch (opcao)
        {
        case 1:
            inscrever_atleta(inscritos, &qtd_inscritos);
            break;

        case 2:
            listar_inscricoes(inscritos, qtd_inscritos);
            break;

        case 3:
            listar_categorias(inscritos, qtd_inscritos);
            break;

        case 4:
            editar_inscricao(inscritos, qtd_inscritos);
            break;
        
        case 5:
            listar_Pagamentos(pagamentos, qtd_inscritos);
            break;

        case 0:
            break;

        default:
            printf("\nOpcao invalida!\n");
            pausar();
            break;
        }

    } while (opcao != 0);

    return 0;
}