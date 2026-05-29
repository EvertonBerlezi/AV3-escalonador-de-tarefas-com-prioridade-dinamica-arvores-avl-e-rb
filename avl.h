#ifndef AVL_H
#define AVL_H

#include "processo.h"

// no da arvore AVL que armazena um processo.
typedef struct NoAVL
{
    Processo processo;
    struct NoAVL *esq;
    struct NoAVL *dir;
    int altura;
} NoAVL;

// insere um processo na arvore AVL e retorna a nova raiz.
NoAVL *avlInserir(NoAVL *raiz, const Processo *processo);

// Remove o processo de maior prioridade (o maximo) e retorna a nova raiz.
NoAVL *avlRemoverMaximo(NoAVL *raiz, Processo *saida);

// Retorna o no de maior prioridade sem removelo.
NoAVL *avlBuscarMaximo(NoAVL *raiz);

// Coleta todos os processos em ordem crescente de prioridade.
void avlColetarInOrder(NoAVL *raiz, Processo *buffer, int *indice);

// Incrementa o tempo de espera de todos os processos na arvore.
void avlIncrementarEspera(NoAVL *raiz);

// Aplica aging nos processos: aumenta prioridade e reconstroi a arvore.
void avlAging(NoAVL **raiz, long *inversoes, int prioridadeUltimoExecutado);

// Libera memoria da arvore AVL.
void avlLiberar(NoAVL *raiz);

// Retorna o numero de rotacoes realizadas pela AVL.
long avlObterRotacoes();

#endif
