#include <stdio.h>
#include <string.h>
#include "cache_simples.h"

void cache_inicializar(Cache *cache)
{
    memset(cache, 0, sizeof(Cache));
}

bool cache_acessar(Cache *cache, uint32_t endereco)
{
    cache->total_acessos++;

    // endereco = | Tag | Indice | Offset |
    uint32_t indice = (endereco / TAM_LINHA) % NUM_LINHAS;
    uint32_t tag    = endereco / (TAM_LINHA * NUM_LINHAS);

    LinhaCache *linha = &cache->linhas[indice];

    if (linha->valido && linha->tag == tag)
    {
        // HIT: o dado ja esta na cache
        cache->hits++;
        return true;
    }

    // MISS: traz a linha "da memoria" para a cache
    cache->misses++;
    linha->valido = true;
    linha->tag = tag;
    return false;
}

void cache_imprimir_relatorio(const Cache *cache)
{
    double taxa = cache->total_acessos > 0
        ? (100.0 * cache->hits) / cache->total_acessos
        : 0.0;

    printf("\n===== Relatorio da cache =====\n");
    printf("Total de acessos: %d\n", cache->total_acessos);
    printf("Hits:             %d\n", cache->hits);
    printf("Misses:           %d\n", cache->misses);
    printf("Taxa de acerto:   %.2f%%\n", taxa);
    printf("===============================\n");
}
