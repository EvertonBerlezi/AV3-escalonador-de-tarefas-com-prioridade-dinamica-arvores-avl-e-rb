#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "processo.h"
#include "avl.h"
#include "rb.h"

// Insere varios processos aleatorios nas duas arvores.
static void inserirProcessos(NoAVL **raizAvl, NodoRb **raizRb, int quantidade)
{
    for (int i = 0; i < quantidade; ++i)
    {
        Processo processo = criaProcessoAleatorio();
        *raizAvl = avlInserir(*raizAvl, &processo);
        inserirRb(raizRb, &processo);
    }
}

// Incrementa o tempo de espera em todas as estruturas.
static void incrementarEsperaTodos(NoAVL *raizAvl, NodoRb *raizRb)
{
    avlIncrementarEspera(raizAvl);
    incrementarEsperaRb(raizRb);
}

// Aplica aging em ambas as arvores, contando inversoes potencialmente prevenidas.
static void envelhecerTodos(NoAVL **raizAvl, NodoRb **raizRb, long *inversoesPrevistas, int prioridadeUltimoExecutado)
{
    avlAging(raizAvl, inversoesPrevistas, prioridadeUltimoExecutado);
    envelhecerRb(raizRb, NULL, prioridadeUltimoExecutado);
}

// Conta quantos nos existem na arvore AVL.
static int contarNosAvl(NoAVL *raiz)
{
    if (!raiz)
        return 0;
    return 1 + contarNosAvl(raiz->esq) + contarNosAvl(raiz->dir);
}

int main()
{
    srand(12345); // Semente fixa para resultados reproduziveis.
    inicializarRb();

    NoAVL *raizAvl = NULL;
    NodoRb *raizRb = obterNilRb();

    long tempoTotalEspera = 0;
    long processosFinalizados = 0;
    long inversoesPrevistas = 0;

    // Inicializa a simulacao com 20 processos.
    inserirProcessos(&raizAvl, &raizRb, 20);

    for (int ciclo = 1; ciclo <= CICLOS_SIMULACAO; ++ciclo)
    {
        // Chegadas aleatorias de novos processos.
        if (rand() % 100 < 45)
        {
            int chegada = 1 + (rand() % 3);
            int ativos = contarNosAvl(raizAvl);
            if (ativos + chegada > MAX_PROCESSOS)
                chegada = MAX_PROCESSOS - ativos;
            if (chegada > 0)
                inserirProcessos(&raizAvl, &raizRb, chegada);
        }

        Processo processoAvl = {0};
        Processo processoRb = {0};
        if (raizAvl != NULL && raizRb != obterNilRb())
        {
            NoAVL *noMaxAvl = avlBuscarMaximo(raizAvl);
            processoAvl = noMaxAvl->processo;
            Processo maxRb = acharMaximoRb(raizRb)->processo;
            processoRb = maxRb;
        }
        else
        {
            processoAvl.pid = -1;
            processoRb.pid = -1;
        }

        if (processoAvl.pid != -1 && processoRb.pid != -1)
        {
            int prioridadeUltimoExecutado = processoAvl.prioridade;
            Processo execAvl;
            raizAvl = avlRemoverMaximo(raizAvl, &execAvl);
            Processo execRb;
            removerMaximoRb(&raizRb, &execRb);

            execAvl.burst -= 1;
            execRb.burst -= 1;

            if (execAvl.burst > 0)
            {
                execAvl.prioridade = execAvl.prioridade > PRIORIDADE_MINIMA ? execAvl.prioridade - 1 : PRIORIDADE_MINIMA;
                execRb.prioridade = execRb.prioridade > PRIORIDADE_MINIMA ? execRb.prioridade - 1 : PRIORIDADE_MINIMA;
                execAvl.tempoEspera = 0;
                execRb.tempoEspera = 0;
                raizAvl = avlInserir(raizAvl, &execAvl);
                inserirRb(&raizRb, &execRb);
            }
            else
            {
                tempoTotalEspera += execAvl.tempoEspera;
                processosFinalizados += 1;
            }

            incrementarEsperaTodos(raizAvl, raizRb);
            if (ciclo % INTERVALO_ENVELHECIMENTO == 0)
                envelhecerTodos(&raizAvl, &raizRb, &inversoesPrevistas, prioridadeUltimoExecutado);
        }
        else
        {
            incrementarEsperaTodos(raizAvl, raizRb);
            if (ciclo % INTERVALO_ENVELHECIMENTO == 0)
                envelhecerTodos(&raizAvl, &raizRb, &inversoesPrevistas, 0);
        }

        // Remocao aleatoria de processos para testar dinamica de saida.
        if (rand() % 100 < 5 && raizAvl != NULL && raizRb != obterNilRb())
        {
            Processo removidoAvl;
            Processo removidoRb;
            raizAvl = avlRemoverMaximo(raizAvl, &removidoAvl);
            removerMaximoRb(&raizRb, &removidoRb);
            tempoTotalEspera += removidoAvl.tempoEspera;
            processosFinalizados += 1;
        }
    }

    double esperaMedia = processosFinalizados > 0 ? (double)tempoTotalEspera / processosFinalizados : 0.0;
    double rotacoesAvlPorCiclo = (double)avlObterRotacoes() / CICLOS_SIMULACAO;
    double rotacoesRbPorCiclo = (double)obterRotacoesRb() / CICLOS_SIMULACAO;

    printf("Simulacao de %d ciclos com ate %d processos\n", CICLOS_SIMULACAO, MAX_PROCESSOS);
    printf("Processos finalizados: %ld\n", processosFinalizados);
    printf("Tempo medio de espera: %.2f ciclos\n", esperaMedia);
    printf("Rotacoes AVL totais: %ld\n", avlObterRotacoes());
    printf("Rotacoes RB totais: %ld\n", obterRotacoesRb());
    printf("Rotacoes AVL por ciclo: %.4f\n", rotacoesAvlPorCiclo);
    printf("Rotacoes RB por ciclo: %.4f\n", rotacoesRbPorCiclo);
    printf("Inversoes de prioridade prevenidas pelo aging: %ld\n", inversoesPrevistas);

    avlLiberar(raizAvl);
    liberarRb(raizRb);
    return 0;
}
