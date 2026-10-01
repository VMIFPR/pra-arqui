#include <stdio.h>
#include "cache_simples.h"

int main(void)
{
    Cache cache;
    cache_inicializar(&cache);

    // Teste simples: acessa um vetor de 20 posicoes sequencialmente,
    // igual ao exemplo de localidade espacial visto em aula.
    printf("Simulando acesso sequencial a um vetor de 20 posicoes...\n");

    for (uint32_t endereco = 0; endereco < 20; endereco++)
    {
        bool hit = cache_acessar(&cache, endereco);
        printf("Endereco %2u -> %s\n", endereco, hit ? "HIT" : "MISS");
    }

    cache_imprimir_relatorio(&cache);

    return 0;
}
