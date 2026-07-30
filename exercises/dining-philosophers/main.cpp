#include <omp.h>
#include <vector>
#include <fstream>
#include <chrono>
#include <iostream>
using namespace std;

#include "Filosofo.h"

int contarFilosofosComiendo(const vector< Filosofo >& filos);
int contarFilosofosHambrientos(const vector< Filosofo >& filos);
int contarFilosofosPensando(const vector< Filosofo >& filos);
bool verDeadlock();

int main()
{
	typedef std::chrono::high_resolution_clock myclock;
	myclock::time_point beginning = myclock::now();
	fstream resultados("resultados.txt", ios::out);

	int cfth = 0; // cantidad de filósofos, tenedores o hilos
	int ci = 0; // cantidad de iteraciones
	int cex = 0; // cantidad de experimentos
	int ca_fh = 0; // cantidad acumulada de filósofos hambrientos hasta t en un experimento
	int ca_fc = 0; // cantidad acumulada de filósofos comiendo hasta t en un experimento
	int ca_fp = 0; // cantidad acumulada de filósofos pensando hasta t en un experimento
	int c_deadlocks = 0; // cantidad de deadlocks hasta t en un experimento

	cout << "Digite la cantidad de filosofos/tenedores/hilos: "; cin >> cfth;
	cout << "Digite la cantidad de iteraciones: "; cin >> ci;
	cout << "Digite la cantidad de experimentos: "; cin >> cex;

	Filosofo::cft = cfth;
	Filosofo::inicializarFilosofos();
	Filosofo::inicializarTenedores();

	// obtain a seed from the timer
	myclock::duration d = myclock::now() - beginning;
	unsigned seed = d.count();
	Filosofo::generator.seed(seed);

	for (int ex = 0; ex < cex; ex++)
	{
# pragma omp parallel num_threads(cfth) shared(Filosofo::filosofos, Filosofo::tenedores, Filosofo::generator, Filosofo::distribution)
		{
			int mid = omp_get_thread_num();
			for (int i = 0; i < ci; i++)
			{
# pragma critical
				Filosofo::filosofos[mid].cambiarEstado();
# pragma barrier
				if (mid == 0) {
					int cfc = contarFilosofosComiendo(Filosofo::filosofos);
					int cfh = contarFilosofosHambrientos(Filosofo::filosofos);
					int cfp = contarFilosofosPensando(Filosofo::filosofos);
					ca_fc += cfc; ca_fh += cfh; ca_fp += cfp;
					//cout << "ITR# " << i << ' ';
					//cout << "filos comiendo: " << cfc << '/';
					//cout << "filos hambrientos: " << cfh << '/';
					//cout << "filos pensando: " << cfp << endl;
					//cout << "ITR# " << i << ' ';
					//cout << "promedio de filos comiendo: " << (1.)*ca_fc / i << '/';
					//cout << "promedio de filos hambrientos: " << (1.)*ca_fh / i << '/';
					//cout << "promedio de filos pensando: " << (1.)*ca_fp / i << endl;
					if ((cfh == cfth) && verDeadlock()) {
						resultados << "ITR-deadlock: " << i << endl;
						for (auto& t : Filosofo::tenedores)
							resultados << t.first << ',';
						resultados << endl;
						c_deadlocks++;
					}
				}
# pragma barrier
			}
		}
		//resultados << "Cuánto comieron los filos: " << endl;
		//int cc = 0; // cantidad que comieron entre todos
		//for (auto& f : Filosofo::filosofos) {
		//	resultados << "filo# " << f.obtId() << " comio " << f.obtCMC() << endl;
		//	cc += f.obtCMC();
		//}
		//resultados << "Sumatoria de los promedios: " << (1.)*ca_fc / ci + (1.)*ca_fh / ci + (1.)*ca_fp / ci << endl;
		//resultados << "Sumatoria de lo que comieron: " << cc << endl;
		//resultados << "Promedio de los promedios: " << ((1.)*ca_fc / ci + (1.)*ca_fh / ci + (1.)*ca_fp / ci) / 3 << endl;
		//resultados << "Promedio de lo que comieron: " << 1.*(cc / 5) << endl;
		for (auto& f : Filosofo::filosofos)
			resultados << "El filosofo " << f.obtId() << " comio " << f.obtCMC() << endl;
		resultados << "**** Cantidad de deadlocks: " << c_deadlocks << endl;
		resultados << "*****************************************************************" << endl;

		// preparación para el siguiente experimento;
		// obtain a seed from the timer
		myclock::duration d = myclock::now() - beginning;
		seed = d.count() * ex;
		Filosofo::generator.seed(seed);
		Filosofo::distribution.reset();
		Filosofo::inicializarFilosofos();
		Filosofo::inicializarTenedores();
		ca_fc = 0; ca_fh = 0; ca_fp = 0; c_deadlocks = 0;
	}
	resultados.close();
}

int contarFilosofosComiendo(const vector< Filosofo >& filos)
{
	int r = 0;
	for (const auto& f : filos)
		f.obtEstado() == Filosofo::comiendo ? r++ : r += 0;
	return r;
}

int contarFilosofosHambrientos(const vector< Filosofo >& filos)
{
	int r = 0;
	for (const auto& f : filos)
		f.obtEstado() == Filosofo::hambriento ? r++ : r += 0;
	return r;
}

int contarFilosofosPensando(const vector< Filosofo >& filos)
{
	int r = 0;
	for (const auto& f : filos)
		f.obtEstado() == Filosofo::pensando ? r++ : r += 0;
	return r;
}

bool verDeadlock()
{
	bool rt = true;
	for (auto& t : Filosofo::tenedores)
		if (t.first == -1) {
			rt = false;
			break;
		}
	return rt;
}