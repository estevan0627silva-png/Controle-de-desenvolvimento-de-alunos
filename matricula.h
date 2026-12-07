#ifndef MATRICULA_H
#define MATRICULA_H
#define MAX_INSCRITOS 50

typedef struct 
{
   int id;
   char nome[50];
   int idade;

}Inscricao;



void inscrever_atleta();
void listar_inscricoes();
int gerar_id();
void listar_categorias();
void editar_inscricao();

#endif