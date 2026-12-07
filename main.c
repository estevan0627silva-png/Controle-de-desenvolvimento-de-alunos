#include <stdio.h>
#include <string.h>
#include "util.h"
#include "matricula.h"

int main()
{
    int opcao;


    do
    {
        limpar_tela();
        printf("1 - Inscrever Atleta\n");
        printf("2 - Listar Inscritos\n");
        printf("3 - Listar Categorias\n");
        printf("4 - Editar Inscricao\n");
        printf("0 - Fechar\n");
        scanf("%d", &opcao);
        limpar_buffer();

        switch (opcao)
        {
        case 1:
          
           inscrever_atleta();
           break;

        case 2:
            
            listar_inscricoes();
            break;
        
        case 3:

            listar_categorias();
            break;

        case 4:
          
            editar_inscricao();
            break;

        default:
            break;
        }

    } while (opcao != 0);

    return 0;
}