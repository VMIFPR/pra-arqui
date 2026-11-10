#include <iostream>
#include "memoria.h"
#include "processador.h"

using namespace std;

int main()
{
	// da memoria principal ate o L1 (cada cache aponta para o proximo nivel)
	MemoriaPrincipal ram("RAM", 100);
	Cache l2("L2", 20, 8, 256, 64, WRITE_BACK, &ram);
	Cache l1("L1", 2, 4, 64, 64, WRITE_THROUGH, &l2);

	Processador cpu(&l1, SEQUENCIAL, 16384, 64, 5000);

	cout << "padrao sequencial\n";

	long long tempo = cpu.executar();

	cout << "Tempo total: " << tempo << " ciclos\n";
	l1.imprimir();
	l2.imprimir();
	ram.imprimir();

	return 0;
}
