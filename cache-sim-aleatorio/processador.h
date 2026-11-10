#ifndef PROCESSADOR_H
#define PROCESSADOR_H

#include "memoria.h"

enum Padrao { SEQUENCIAL, ALEATORIO };

class Processador {
private:
	NivelMemoria *primeiro_nivel;
	Padrao padrao;
	long long tamanho_buffer;
	long long stride;
	long long num_acessos;

public:
	Processador(NivelMemoria *primeiro_nivel, Padrao padrao, long long tamanho_buffer,
	            long long stride, long long num_acessos);

	// faz todos os acessos e retorna o tempo total em ciclos
	long long executar();
};

#endif
