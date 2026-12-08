#ifndef PAGAMENTO_H
#define PAGAMENTO_H

#include "matricula.h"

typedef struct 
{
   Inscricao pagador;
    int situacao;
    float valor;
}Pagamento;

void carregar_pagamentos(Inscricao inscricoes[], Pagamento pagamentos[],int qtd);
void listar_Pagamentos(Pagamento pagamentos[], int qtd);

#endif