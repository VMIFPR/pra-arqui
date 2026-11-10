#ifndef MEMORIA_H
#define MEMORIA_H

#include <string>
#include <vector>

enum TipoAcesso { LEITURA, ESCRITA };
enum PoliticaEscrita { WRITE_THROUGH, WRITE_BACK };

// Classe base de todos os niveis da hierarquia
class NivelMemoria {
protected:
	std::string nome;
	int latencia;

public:
	NivelMemoria(std::string nome, int latencia) : nome(nome), latencia(latencia) {}
	virtual ~NivelMemoria() {}

	// retorna o tempo (em ciclos) gasto no acesso
	virtual long long acessar(long long endereco, TipoAcesso tipo) = 0;
	virtual void imprimir() = 0;

	// so as caches tem tamanho de linha (memoria principal retorna 0)
	virtual int tamanho_linha() { return 0; }
};


class MemoriaPrincipal : public NivelMemoria {
private:
	long long leituras = 0;
	long long escritas = 0;

public:
	MemoriaPrincipal(std::string nome, int latencia) : NivelMemoria(nome, latencia) {}

	long long acessar(long long endereco, TipoAcesso tipo) override;
	void imprimir() override;
};


struct Linha {
	bool valida = false;
	bool suja = false;
	long long tag = 0;
	long long ultimo_uso = 0;   // para o LRU
};

class Cache : public NivelMemoria {
private:
	int associatividade;
	int num_conjuntos;
	int tam_linha;
	PoliticaEscrita politica;
	NivelMemoria *proximo;

	std::vector< std::vector<Linha> > conjuntos;
	long long relogio = 0;

	long long leituras = 0;
	long long escritas = 0;
	long long hits = 0;
	long long misses = 0;

public:
	Cache(std::string nome, int latencia, int associatividade, int num_conjuntos,
	      int tam_linha, PoliticaEscrita politica, NivelMemoria *proximo);

	long long acessar(long long endereco, TipoAcesso tipo) override;
	void imprimir() override;
	int tamanho_linha() override { return tam_linha; }
};

#endif
