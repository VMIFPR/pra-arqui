#include <iostream>
#include "memoria.h"
#include "processador.h"

using namespace std;

void simular(Padrao padrao, string nome_padrao)
{
	MemoriaPrincipal ram("RAM", 100);
	Cache l2("L2", 20, 8, 256, 64, WRITE_BACK, &ram);
	Cache l1("L1", 2, 4, 64, 64, WRITE_THROUGH, &l2);

	Processador cpu(&l1, padrao, 16384, 64, 5000);

	cout << "padrao " << nome_padrao << "\n";

	long long tempo = cpu.executar();

	cout << "Tempo total: " << tempo << " ciclos\n";
	l1.imprimir();
	l2.imprimir();
	ram.imprimir();
}

int main(int argc, char *argv[])
{
	string escolha = "ambos";

	if (argc > 1)
		escolha = argv[1];

	if (escolha == "sequencial") {
		simular(SEQUENCIAL, "sequencial");
	}
	else if (escolha == "aleatorio") {
		simular(ALEATORIO, "aleatorio");
	}
	else if (escolha == "ambos") {
		simular(SEQUENCIAL, "sequencial");
		cout << "\n";
		simular(ALEATORIO, "aleatorio");
	}
	else {
		cout << "Uso: " << argv[0] << " [sequencial|aleatorio|ambos]\n";
		return 1;
	}

	return 0;
}
