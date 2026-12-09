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
    int qtd_pagamentos = carregar_pagamentos(pagamentos);
    sincronizar_pagamentos(inscritos, qtd_inscritos, pagamentos, &qtd_pagamentos);
    int opcao = -1;

    do
    {
        limpar_tela();
        printf("Inscritos carregados: %d/%d\n\n", qtd_inscritos, MAX_INSCRITOS);
        printf("1 - Inscrever Atleta\n");
        printf("2 - Listar Inscritos\n");
        printf("3 - Listar Categorias\n");
        printf("4 - Listar Pagamentos\n");
        printf("5 - Manipular Inscricoes\n");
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
            sincronizar_pagamentos(inscritos, qtd_inscritos, pagamentos, &qtd_pagamentos);
            break;

        case 2:
            listar_inscricoes(inscritos, qtd_inscritos);
            break;

        case 3:
            listar_categorias(inscritos, qtd_inscritos);
            break;

        case 4:
            listar_Pagamentos(pagamentos, qtd_pagamentos);
            break;

        case 5:
            manipular_inscricoes(inscritos, &qtd_inscritos, pagamentos, &qtd_pagamentos);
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
