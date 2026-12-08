#include "util.h"
#include <stdio.h>
#include "pagamento.h"
#include "matricula.h"

void carregar_pagamentos(Inscricao inscricoes[], Pagamento pagamentos[], int qtd)
{
    if (qtd == 0)
    {
        printf("Nenhum inscrito encontrado.");
    }
    

    for (int i = 0; i < qtd; i++)
    {
        pagamentos[i].pagador = inscricoes[i];
        if (pagamentos[i].pagador.idade >= 18)
        {
            pagamentos[i].valor = 100.0;
        }
        else if (pagamentos[i].pagador.idade < 18)
        {
            pagamentos[i].valor = 50.0;
        }
    }
}

void listar_Pagamentos(Pagamento pagamentos[], int qtd)
{
    limpar_tela();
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

