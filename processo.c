#include "processo.h"

// contador global para atribuir pid a cada processo criado
static int proximoPid = 1;

// diferenca entre prioridades ou pid para desempate
int compararProcesso(const Processo *a, const Processo *b)
{
    if (a->prioridade != b->prioridade)
        return a->prioridade - b->prioridade;
    return a->pid - b->pid;
}

// gera um processo com prioridade e burst aleatorios
Processo criaProcessoAleatorio()
{
    Processo p;
    p.pid = proximoPid++;
    p.prioridade = (rand() % PRIORIDADE_MAXIMA) + 1; // numero entre 1 e 20
    p.tempoEspera = 0;
    p.burst = (rand() % 10) + 1; // numero entre 1 e 10
    return p;
}