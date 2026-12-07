#ifndef PAGAMENTO_H
#define PAGAMENTO_H

#include "matricula.h"

typedef struct 
{
   Inscricao pagador;
    int situaçao;
    float valor;
}Pagamento;



#endif