#include <cstdlib>
#include "processador.h"

Processador::Processador(NivelMemoria *primeiro_nivel, Padrao padrao, long long tamanho_buffer,
                         long long stride, long long num_acessos)
{
	this->primeiro_nivel = primeiro_nivel;
	this->padrao = padrao;
	this->tamanho_buffer = tamanho_buffer;
	this->stride = stride;
	this->num_acessos = num_acessos;

	srand(1);
}

long long Processador::executar()
{
	long long tempo_total = 0;
	long long endereco = 0;

	for (long long i = 0; i < num_acessos; i++) {
		if (padrao == ALEATORIO)
			endereco = rand() % tamanho_buffer;

		TipoAcesso tipo = (rand() % 2 == 0) ? LEITURA : ESCRITA;

		tempo_total += primeiro_nivel->acessar(endereco, tipo);

		if (padrao == SEQUENCIAL) {
			endereco += stride;
			if (endereco >= tamanho_buffer)
				endereco = 0;
		}
	}

	return tempo_total;
}
