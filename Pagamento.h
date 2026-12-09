#ifndef PAGAMENTO_H
#define PAGAMENTO_H

#include "matricula.h"

typedef struct 
{
    Inscricao pagador;
    int situacao; /* 0 = Pendente, 1 = Pago */
    float valor;
} Pagamento;

float calcular_valor_inscricao(int idade);
int carregar_pagamentos(Pagamento pagamentos[]);
void salvar_pagamentos(Pagamento pagamentos[], int qtd);
void sincronizar_pagamentos(Inscricao inscricoes[], int qtd_insc, Pagamento pagamentos[], int *qtd_pag);
void listar_Pagamentos(Pagamento pagamentos[], int qtd);
void manipular_inscricoes(Inscricao inscritos[], int *qtd_insc, Pagamento pagamentos[], int *qtd_pag);

#endif