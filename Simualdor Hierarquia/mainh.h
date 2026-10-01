#ifndef CACHE_SIMPLES_H
#define CACHE_SIMPLES_H

#include <stdint.h>
#include <stdbool.h>

// Versão inicial/simplificada: apenas mapeamento direto.
// Próximos passos: LRU, conjunto-associativo, write-back.

#define NUM_LINHAS    16   // numero de linhas da cache
#define TAM_LINHA     4    // palavras por linha


typedef struct
{
    bool     valido;
    uint32_t tag;
} LinhaCache;


typedef struct
{
    LinhaCache linhas[NUM_LINHAS];

    int total_acessos;
    int hits;
    int misses;
} Cache;


void cache_inicializar(Cache *cache);

// Simula um acesso de memoria. Retorna true se foi HIT, false se foi MISS.
bool cache_acessar(Cache *cache, uint32_t endereco);

void cache_imprimir_relatorio(const Cache *cache);

#endif
