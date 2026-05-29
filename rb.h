#ifndef RB_H
#define RB_H

#include "processo.h"

// Cores dos nos na arvore Rubro-Negra.
typedef enum
{
    VERMELHO,
    PRETO
} Cor;

// No da arvore Rubro-Negra que armazena um processo.
typedef struct NodoRb
{
    Processo processo;
    Cor cor;
    struct NodoRb *esquerda;
    struct NodoRb *direita;
    struct NodoRb *pai;
} NodoRb;

// Inicializa a raiz sentinela nil da arvore Rubro-Negra.
void inicializarRb();

// Retorna o no nil usado como sentinela na arvore.
NodoRb *obterNilRb();

// Insere um processo na arvore Rubro-Negra.
NodoRb *inserirRb(NodoRb **raiz, const Processo *processo);

// Remove o processo de maior prioridade e retorna a nova raiz.
NodoRb *removerMaximoRb(NodoRb **raiz, Processo *saida);

// Retorna o no com maior prioridade sem removelo.
NodoRb *acharMaximoRb(NodoRb *raiz);

// Coleta todos os processos em ordem crescente de prioridade.
void percorrerInOrderRb(NodoRb *raiz, Processo *vetor, int *indice);

// Incrementa o tempo de espera de todos os processos da arvore.
void incrementarEsperaRb(NodoRb *raiz);

// Aplica aging em todos os processos e reconstroi a arvore.
void envelhecerRb(NodoRb **raiz, long *inversoesPrevistas, int ultimaPrioridadeExecutada);

// Libera todos os nos da arvore Rubro-Negra.
void liberarRb(NodoRb *raiz);

// Retorna o numero de rotacoes realizadas pela arvore.
long obterRotacoesRb();

#endif // RB_H
