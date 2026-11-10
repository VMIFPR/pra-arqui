#include <iostream>
#include <cstdlib>
#include "memoria.h"

using namespace std;

// ---------- Memoria principal ----------

long long MemoriaPrincipal::acessar(long long endereco, TipoAcesso tipo)
{
	if (tipo == LEITURA)
		leituras++;
	else
		escritas++;

	return latencia;
}

void MemoriaPrincipal::imprimir()
{
	cout << "\n--- " << nome << " (memoria principal) ---\n";
	cout << "Leituras: " << leituras << "\n";
	cout << "Escritas: " << escritas << "\n";
}

// ---------- Cache ----------

Cache::Cache(string nome, int latencia, int associatividade, int num_conjuntos,
             int tam_linha, PoliticaEscrita politica, NivelMemoria *proximo)
	: NivelMemoria(nome, latencia)
{
	this->associatividade = associatividade;
	this->num_conjuntos = num_conjuntos;
	this->tam_linha = tam_linha;
	this->politica = politica;
	this->proximo = proximo;

	// o tamanho da linha tem que ser igual em todas as caches
	if (proximo->tamanho_linha() != 0 && proximo->tamanho_linha() != tam_linha) {
		cout << "Erro: tamanho da linha diferente entre as caches\n";
		exit(1);
	}

	conjuntos.resize(num_conjuntos, vector<Linha>(associatividade));
}

long long Cache::acessar(long long endereco, TipoAcesso tipo)
{
	relogio++;
	if (tipo == LEITURA)
		leituras++;
	else
		escritas++;

	// divide o endereco
	long long bloco = endereco / tam_linha;
	int conjunto = bloco % num_conjuntos;
	long long tag = bloco / num_conjuntos;

	long long tempo = latencia;
	vector<Linha> &vias = conjuntos[conjunto];

	// procura a tag no conjunto (hit)
	for (int i = 0; i < associatividade; i++) {
		if (vias[i].valida && vias[i].tag == tag) {
			hits++;
			vias[i].ultimo_uso = relogio;

			if (tipo == ESCRITA) {
				if (politica == WRITE_THROUGH)
					tempo += proximo->acessar(endereco, ESCRITA);
				else
					vias[i].suja = true;
			}
			return tempo;
		}
	}

	// miss: escolhe a linha que sera substituida
	misses++;
	int vitima = 0;
	for (int i = 0; i < associatividade; i++) {
		if (!vias[i].valida) {          // tem linha livre
			vitima = i;
			break;
		}
		if (vias[i].ultimo_uso < vias[vitima].ultimo_uso)   // LRU
			vitima = i;
	}

	Linha &v = vias[vitima];

	// write-back: se a linha esta suja, grava ela no proximo nivel antes
	if (v.valida && v.suja) {
		long long endereco_vitima = (v.tag * num_conjuntos + conjunto) * tam_linha;
		tempo += proximo->acessar(endereco_vitima, ESCRITA);
	}

	// busca a linha nova no proximo nivel
	tempo += proximo->acessar(endereco, LEITURA);

	v.valida = true;
	v.tag = tag;
	v.suja = false;
	v.ultimo_uso = relogio;

	if (tipo == ESCRITA) {
		if (politica == WRITE_THROUGH)
			tempo += proximo->acessar(endereco, ESCRITA);
		else
			v.suja = true;
	}

	return tempo;
}

void Cache::imprimir()
{
	double tamanho_kb = (double) associatividade * num_conjuntos * tam_linha / 1024;
	double taxa_miss = 0;
	if (hits + misses > 0)
		taxa_miss = 100.0 * misses / (hits + misses);

	cout << "\n--- " << nome << " (cache) ---\n";
	cout << "Tamanho: " << tamanho_kb << " KB\n";
	cout << "Leituras: " << leituras << "\n";
	cout << "Escritas: " << escritas << "\n";
	cout << "Hits: " << hits << "\n";
	cout << "Misses: " << misses << "\n";
	cout << "Taxa de misses: " << taxa_miss << " %\n";
}
