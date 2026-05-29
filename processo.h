#ifndef PROCESSO_H
#define PROCESSO_H

#include <stdlib.h>

// constantes para configuracao da simulacao
#define MAX_PROCESSOS 200
#define CICLOS_SIMULACAO 10000
#define INTERVALO_ENVELHECIMENTO 10
#define PRIORIDADE_MINIMA 1
#define PRIORIDADE_MAXIMA 20

// struct para guardar informacoes de cada processo no scheduler
typedef struct Processo
{
    int pid;
    int prioridade;
    int tempoEspera;
    int burst;
} Processo;

// compara dois processos por prioridade e pid
int compararProcesso(const Processo *a, const Processo *b);

// gera um processo com prioridade e burst aleatorios
Processo criaProcessoAleatorio();

#endif