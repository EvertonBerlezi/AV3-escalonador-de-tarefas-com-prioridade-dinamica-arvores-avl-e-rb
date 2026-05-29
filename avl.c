#include "avl.h"
#include "processo.h"
#include <stdlib.h>

// Contador global de rotacoes realizadas pela arvore AVL.
static long avlRotacoes = 0;

// Retorna a altura do no em uma arvore AVL.
static int alturaAvl(NoAVL *no)
{
    if (no)
        return no->altura;
    else
        return 0;
}

// Calcula o fator de balanceamento do no.
static int fatorBalanceamentoAvl(NoAVL *no)
{
    if (no)
        return alturaAvl(no->esq) - alturaAvl(no->dir);
    else
        return 0;
}

// Atualiza a altura de um no com base nos filhos.
static void atualizarAlturaAvl(NoAVL *no)
{
    int alturaEsquerda = alturaAvl(no->esq);
    int alturaDireita = alturaAvl(no->dir);

    if (alturaEsquerda > alturaDireita)
        no->altura = 1 + alturaEsquerda;
    else
        no->altura = 1 + alturaDireita;
}

// Rotacao direita para rebalancear a arvore.
static NoAVL *rotacionarDireitaAvl(NoAVL *raiz)
{
    NoAVL *filhoEsquerdo = raiz->esq;
    NoAVL *subArvoreDireitaDoEsquerdo = filhoEsquerdo->dir;
    filhoEsquerdo->dir = raiz;
    raiz->esq = subArvoreDireitaDoEsquerdo;
    atualizarAlturaAvl(raiz);
    atualizarAlturaAvl(filhoEsquerdo);
    avlRotacoes++;
    return filhoEsquerdo;
}

// Rotacao esquerda para rebalancear a arvore.
static NoAVL *rotacionarEsquerdaAvl(NoAVL *raiz)
{
    NoAVL *filhoDireito = raiz->dir;
    NoAVL *subArvoreEsquerdaDoDireito = filhoDireito->esq;
    filhoDireito->esq = raiz;
    raiz->dir = subArvoreEsquerdaDoDireito;
    atualizarAlturaAvl(raiz);
    atualizarAlturaAvl(filhoDireito);
    avlRotacoes++;
    return filhoDireito;
}

// Balanceia o no depois de insercao ou remocao.
static NoAVL *balancearAvl(NoAVL *raiz)
{
    if (!raiz)
        return NULL;
    atualizarAlturaAvl(raiz);
    int bal = fatorBalanceamentoAvl(raiz);
    if (bal > 1)
    {
        if (fatorBalanceamentoAvl(raiz->esq) < 0)
            raiz->esq = rotacionarEsquerdaAvl(raiz->esq);
        return rotacionarDireitaAvl(raiz);
    }
    if (bal < -1)
    {
        if (fatorBalanceamentoAvl(raiz->dir) > 0)
            raiz->dir = rotacionarDireitaAvl(raiz->dir);
        return rotacionarEsquerdaAvl(raiz);
    }
    return raiz;
}

// Insere um processo na arvore e mantem a propriedade AVL.
NoAVL *avlInserir(NoAVL *raiz, const Processo *processo)
{
    if (!raiz)
    {
        NoAVL *novo = (NoAVL *)malloc(sizeof(NoAVL));
        novo->processo = *processo;
        novo->esq = novo->dir = NULL;
        novo->altura = 1;
        return novo;
    }
    int resultadoComparacao = compararProcesso(processo, &raiz->processo);
    if (resultadoComparacao < 0)
        raiz->esq = avlInserir(raiz->esq, processo);
    else
        raiz->dir = avlInserir(raiz->dir, processo);
    return balancearAvl(raiz);
}

// Retorna o no de maior prioridade (direita mais profunda).
NoAVL *avlBuscarMaximo(NoAVL *raiz)
{
    if (raiz)
    {
        if (raiz->dir)
        {
            return avlBuscarMaximo(raiz->dir);
        }
        else
        {
            return raiz;
        }
    }
    else
    {
        return NULL;
    }
}

// Remove o processo de maior prioridade da arvore.
NoAVL *avlRemoverMaximo(NoAVL *raiz, Processo *saida)
{
    if (!raiz)
        return NULL;
    if (!raiz->dir)
    {
        NoAVL *esquerda = raiz->esq;
        if (saida)
            *saida = raiz->processo;
        free(raiz);
        return esquerda;
    }
    raiz->dir = avlRemoverMaximo(raiz->dir, saida);
    return balancearAvl(raiz);
}

// Coleta todos os processos em ordem crescente de prioridade.
void avlColetarInOrder(NoAVL *raiz, Processo *buffer, int *indice)
{
    if (!raiz)
        return;
    avlColetarInOrder(raiz->esq, buffer, indice);
    buffer[(*indice)++] = raiz->processo;
    avlColetarInOrder(raiz->dir, buffer, indice);
}

// Incrementa o tempo de espera de cada processo da arvore.
void avlIncrementarEspera(NoAVL *raiz)
{
    if (!raiz)
        return;
    avlIncrementarEspera(raiz->esq);
    raiz->processo.tempoEspera += 1;
    avlIncrementarEspera(raiz->dir);
}

// Aplica aging: incrementa prioridade de processos em espera e reconstroi a arvore.
void avlAging(NoAVL **raiz, long *inversoes, int prioridadeUltimoExecutado)
{
    if (!*raiz)
        return;
    Processo buffer[MAX_PROCESSOS];
    int contador = 0;
    avlColetarInOrder(*raiz, buffer, &contador);
    for (int i = 0; i < contador; ++i)
    {
        int antiga = buffer[i].prioridade;
        buffer[i].prioridade++;
        if (buffer[i].prioridade > PRIORIDADE_MAXIMA)
            buffer[i].prioridade = PRIORIDADE_MAXIMA;
        if (antiga < prioridadeUltimoExecutado && buffer[i].prioridade >= prioridadeUltimoExecutado)
            (*inversoes)++;
    }
    while (*raiz)
    {
        Processo lixo;
        *raiz = avlRemoverMaximo(*raiz, &lixo);
    }
    for (int i = 0; i < contador; ++i)
        *raiz = avlInserir(*raiz, &buffer[i]);
}

// Libera no e filhos da arvore AVL.
void avlLiberar(NoAVL *raiz)
{
    if (!raiz)
        return;
    avlLiberar(raiz->esq);
    avlLiberar(raiz->dir);
    free(raiz);
}

// Retorna o total de rotacoes executadas na AVL.
long avlObterRotacoes(void)
{
    return avlRotacoes;
}
