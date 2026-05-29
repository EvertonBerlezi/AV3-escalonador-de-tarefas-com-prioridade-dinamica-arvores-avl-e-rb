#include <stdlib.h>
#include "rb.h"
#include "avl.h" // para usar compararProcesso

static NodoRb *nilRb = NULL;
static long rotacoesRb = 0;

// Inicializa o no sentinela nil usado pela arvore Rubro-Negra.
void inicializarRb()
{
    if (!nilRb)
    {
        nilRb = (NodoRb *)malloc(sizeof(NodoRb));
        nilRb->cor = PRETO;
        nilRb->esquerda = nilRb->direita = nilRb->pai = nilRb;
    }
}

// Retorna o sentinela nil da arvore.
NodoRb *obterNilRb()
{
    return nilRb;
}

// Cria um novo no Rubro-Negra com cor vermelha.
static NodoRb *criarNodoRb(const Processo *processo)
{
    NodoRb *nodo = (NodoRb *)malloc(sizeof(NodoRb));
    nodo->processo = *processo;
    nodo->cor = VERMELHO;
    nodo->esquerda = nodo->direita = nodo->pai = nilRb;
    return nodo;
}

// Rotacao a esquerda em torno do no pivot.
static void rotacionarEsquerdaRb(NodoRb **raiz, NodoRb *noDoPivo)
{
    NodoRb *filhoDireito = noDoPivo->direita;
    noDoPivo->direita = filhoDireito->esquerda;
    if (filhoDireito->esquerda != nilRb)
        filhoDireito->esquerda->pai = noDoPivo;
    filhoDireito->pai = noDoPivo->pai;
    if (noDoPivo->pai == nilRb)
        *raiz = filhoDireito;
    else if (noDoPivo == noDoPivo->pai->esquerda)
        noDoPivo->pai->esquerda = filhoDireito;
    else
        noDoPivo->pai->direita = filhoDireito;
    filhoDireito->esquerda = noDoPivo;
    noDoPivo->pai = filhoDireito;
    rotacoesRb++;
}

// Rotacao a direita em torno do no pivot.
static void rotacionarDireitaRb(NodoRb **raiz, NodoRb *noDoPivo)
{
    NodoRb *filhoEsquerdo = noDoPivo->esquerda;
    noDoPivo->esquerda = filhoEsquerdo->direita;
    if (filhoEsquerdo->direita != nilRb)
        filhoEsquerdo->direita->pai = noDoPivo;
    filhoEsquerdo->pai = noDoPivo->pai;
    if (noDoPivo->pai == nilRb)
        *raiz = filhoEsquerdo;
    else if (noDoPivo == noDoPivo->pai->direita)
        noDoPivo->pai->direita = filhoEsquerdo;
    else
        noDoPivo->pai->esquerda = filhoEsquerdo;
    filhoEsquerdo->direita = noDoPivo;
    noDoPivo->pai = filhoEsquerdo;
    rotacoesRb++;
}

// Reequilibra a arvore apos insercao.
static void consertarInsercaoRb(NodoRb **raiz, NodoRb *noInserido)
{
    while (noInserido->pai->cor == VERMELHO)
    {
        if (noInserido->pai == noInserido->pai->pai->esquerda)
        {
            NodoRb *irmao = noInserido->pai->pai->direita;
            if (irmao->cor == VERMELHO)
            {
                noInserido->pai->cor = PRETO;
                irmao->cor = PRETO;
                noInserido->pai->pai->cor = VERMELHO;
                noInserido = noInserido->pai->pai;
            }
            else
            {
                if (noInserido == noInserido->pai->direita)
                {
                    noInserido = noInserido->pai;
                    rotacionarEsquerdaRb(raiz, noInserido);
                }
                noInserido->pai->cor = PRETO;
                noInserido->pai->pai->cor = VERMELHO;
                rotacionarDireitaRb(raiz, noInserido->pai->pai);
            }
        }
        else
        {
            NodoRb *irmao = noInserido->pai->pai->esquerda;
            if (irmao->cor == VERMELHO)
            {
                noInserido->pai->cor = PRETO;
                irmao->cor = PRETO;
                noInserido->pai->pai->cor = VERMELHO;
                noInserido = noInserido->pai->pai;
            }
            else
            {
                if (noInserido == noInserido->pai->esquerda)
                {
                    noInserido = noInserido->pai;
                    rotacionarDireitaRb(raiz, noInserido);
                }
                noInserido->pai->cor = PRETO;
                noInserido->pai->pai->cor = VERMELHO;
                rotacionarEsquerdaRb(raiz, noInserido->pai->pai);
            }
        }
    }
    (*raiz)->cor = PRETO;
}

// Insere um processo na arvore Rubro-Negra.
NodoRb *inserirRb(NodoRb **raiz, const Processo *processo)
{
    NodoRb *novoNodo = criarNodoRb(processo);
    NodoRb *noPai = nilRb;
    NodoRb *noAtual = *raiz;
    while (noAtual != nilRb)
    {
        noPai = noAtual;
        int resultadoComparacao = compararProcesso(processo, &noAtual->processo);
        if (resultadoComparacao < 0)
            noAtual = noAtual->esquerda;
        else
            noAtual = noAtual->direita;
    }
    novoNodo->pai = noPai;
    if (noPai == nilRb)
        *raiz = novoNodo;
    else if (compararProcesso(processo, &noPai->processo) < 0)
        noPai->esquerda = novoNodo;
    else
        noPai->direita = novoNodo;
    novoNodo->esquerda = novoNodo->direita = nilRb;
    novoNodo->cor = VERMELHO;
    consertarInsercaoRb(raiz, novoNodo);
    return *raiz;
}

// Retorna o no de menor valor na subarvore.
static NodoRb *minimoRb(NodoRb *no)
{
    while (no->esquerda != nilRb)
        no = no->esquerda;
    return no;
}

// Retorna o no de maior valor na subarvore.
static NodoRb *maximoRb(NodoRb *no)
{
    while (no->direita != nilRb)
        no = no->direita;
    return no;
}

// Substitui a subarvore em noAntigo por noNovo.
static void transplantarRb(NodoRb **raiz, NodoRb *noAntigo, NodoRb *noNovo)
{
    if (noAntigo->pai == nilRb)
        *raiz = noNovo;
    else if (noAntigo == noAntigo->pai->esquerda)
        noAntigo->pai->esquerda = noNovo;
    else
        noAntigo->pai->direita = noNovo;
    noNovo->pai = noAntigo->pai;
}

// Reequilibra a arvore apos remocao.
static void consertarRemocaoRb(NodoRb **raiz, NodoRb *noProblema)
{
    while (noProblema != *raiz && noProblema->cor == PRETO)
    {
        if (noProblema == noProblema->pai->esquerda)
        {
            NodoRb *irmao = noProblema->pai->direita;
            if (irmao->cor == VERMELHO)
            {
                irmao->cor = PRETO;
                noProblema->pai->cor = VERMELHO;
                rotacionarEsquerdaRb(raiz, noProblema->pai);
                irmao = noProblema->pai->direita;
            }
            if (irmao->esquerda->cor == PRETO && irmao->direita->cor == PRETO)
            {
                irmao->cor = VERMELHO;
                noProblema = noProblema->pai;
            }
            else
            {
                if (irmao->direita->cor == PRETO)
                {
                    irmao->esquerda->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacionarDireitaRb(raiz, irmao);
                    irmao = noProblema->pai->direita;
                }
                irmao->cor = noProblema->pai->cor;
                noProblema->pai->cor = PRETO;
                irmao->direita->cor = PRETO;
                rotacionarEsquerdaRb(raiz, noProblema->pai);
                noProblema = *raiz;
            }
        }
        else
        {
            NodoRb *irmao = noProblema->pai->esquerda;
            if (irmao->cor == VERMELHO)
            {
                irmao->cor = PRETO;
                noProblema->pai->cor = VERMELHO;
                rotacionarDireitaRb(raiz, noProblema->pai);
                irmao = noProblema->pai->esquerda;
            }
            if (irmao->direita->cor == PRETO && irmao->esquerda->cor == PRETO)
            {
                irmao->cor = VERMELHO;
                noProblema = noProblema->pai;
            }
            else
            {
                if (irmao->esquerda->cor == PRETO)
                {
                    irmao->direita->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacionarEsquerdaRb(raiz, irmao);
                    irmao = noProblema->pai->esquerda;
                }
                irmao->cor = noProblema->pai->cor;
                noProblema->pai->cor = PRETO;
                irmao->esquerda->cor = PRETO;
                rotacionarDireitaRb(raiz, noProblema->pai);
                noProblema = *raiz;
            }
        }
    }
    noProblema->cor = PRETO;
}

// Remove o no indicado da arvore Rubro-Negra.
static void removerNodoRb(NodoRb **raiz, NodoRb *noParaRemover)
{
    NodoRb *noSubstituto = noParaRemover;
    NodoRb *filhoParaConsertar;
    Cor corOriginal = noSubstituto->cor;
    if (noParaRemover->esquerda == nilRb)
    {
        filhoParaConsertar = noParaRemover->direita;
        transplantarRb(raiz, noParaRemover, noParaRemover->direita);
    }
    else if (noParaRemover->direita == nilRb)
    {
        filhoParaConsertar = noParaRemover->esquerda;
        transplantarRb(raiz, noParaRemover, noParaRemover->esquerda);
    }
    else
    {
        noSubstituto = minimoRb(noParaRemover->direita);
        corOriginal = noSubstituto->cor;
        filhoParaConsertar = noSubstituto->direita;
        if (noSubstituto->pai == noParaRemover)
        {
            filhoParaConsertar->pai = noSubstituto;
        }
        else
        {
            transplantarRb(raiz, noSubstituto, noSubstituto->direita);
            noSubstituto->direita = noParaRemover->direita;
            noSubstituto->direita->pai = noSubstituto;
        }
        transplantarRb(raiz, noParaRemover, noSubstituto);
        noSubstituto->esquerda = noParaRemover->esquerda;
        noSubstituto->esquerda->pai = noSubstituto;
        noSubstituto->cor = noParaRemover->cor;
    }
    if (corOriginal == PRETO)
        consertarRemocaoRb(raiz, filhoParaConsertar);
    free(noParaRemover);
}

// Retorna o no com maior prioridade.
NodoRb *acharMaximoRb(NodoRb *raiz)
{
    return raiz == nilRb ? nilRb : maximoRb(raiz);
}

// Remove o no de maior prioridade da arvore.
NodoRb *removerMaximoRb(NodoRb **raiz, Processo *saida)
{
    if (*raiz == nilRb)
        return nilRb;
    NodoRb *max = maximoRb(*raiz);
    if (saida)
        *saida = max->processo;
    removerNodoRb(raiz, max);
    return *raiz;
}

// Coleta em ordem crescente de prioridade para aging.
void percorrerInOrderRb(NodoRb *raiz, Processo *vetor, int *indice)
{
    if (raiz == nilRb)
        return;
    percorrerInOrderRb(raiz->esquerda, vetor, indice);
    vetor[(*indice)++] = raiz->processo;
    percorrerInOrderRb(raiz->direita, vetor, indice);
}

// Incrementa o tempo de espera de todos os processos na arvore.
void incrementarEsperaRb(NodoRb *raiz)
{
    if (raiz == nilRb)
        return;
    incrementarEsperaRb(raiz->esquerda);
    raiz->processo.tempoEspera += 1;
    incrementarEsperaRb(raiz->direita);
}

// Aplica aging no Rubro-Negra e reconstroi a arvore.
void envelhecerRb(NodoRb **raiz, long *inversoesPrevistas, int ultimaPrioridadeExecutada)
{
    if (*raiz == nilRb)
        return;
    Processo buffer[MAX_PROCESSOS];
    int contador = 0;
    percorrerInOrderRb(*raiz, buffer, &contador);
    for (int i = 0; i < contador; ++i)
    {
        int prioridadeAntiga = buffer[i].prioridade;
        buffer[i].prioridade++;
        if (buffer[i].prioridade > PRIORIDADE_MAXIMA)
            buffer[i].prioridade = PRIORIDADE_MAXIMA;
        if (inversoesPrevistas != NULL && prioridadeAntiga < ultimaPrioridadeExecutada && buffer[i].prioridade >= ultimaPrioridadeExecutada)
            (*inversoesPrevistas)++;
    }
    while (*raiz != nilRb)
    {
        Processo descartado;
        removerMaximoRb(raiz, &descartado);
    }
    for (int i = 0; i < contador; ++i)
        inserirRb(raiz, &buffer[i]);
}

// Libera a memoria dos nos da arvore Rubro-Negra.
static void liberarSubarvoreRb(NodoRb *raiz)
{
    if (raiz == nilRb || raiz == NULL)
        return;
    liberarSubarvoreRb(raiz->esquerda);
    liberarSubarvoreRb(raiz->direita);
    free(raiz);
}

void liberarRb(NodoRb *raiz)
{
    if (raiz == NULL)
        return;
    if (raiz != nilRb)
        liberarSubarvoreRb(raiz);
    if (nilRb)
    {
        free(nilRb);
        nilRb = NULL;
    }
}

// Retorna o total de rotacoes executadas na Rubro-Negra.
long obterRotacoesRb()
{
    return rotacoesRb;
}
