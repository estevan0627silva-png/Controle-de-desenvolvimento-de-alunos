#ifndef MATRICULA_H
#define MATRICULA_H

#define MAX_INSCRITOS 50


typedef struct
{
    int id;
    char nome[50];
    int idade;
} Inscricao;

int carregar_inscricoes(Inscricao inscritos[]);
void salvar_inscricoes(Inscricao inscritos[], int qtd);
int gerar_id(Inscricao inscritos[], int qtd);
void inscrever_atleta(Inscricao inscritos[], int *qtd);
void listar_inscricoes(Inscricao inscritos[], int qtd);
void listar_categorias(Inscricao inscritos[], int qtd);
void editar_inscricao_por_id(Inscricao inscritos[], int qtd, int id_procurado);
void excluir_inscricao_por_id(Inscricao inscritos[], int *qtd, int id_procurado);

#endif