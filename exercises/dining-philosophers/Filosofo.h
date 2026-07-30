#pragma once

#include <vector>
#include <utility> // para usar pair<>
#include <random>
#include <sstream>
using namespace std;

class Filosofo
{
public:
	enum Estado { hambriento, comiendo, pensando };
	Filosofo();
	~Filosofo();

	int obtId() const;
	Estado obtEstado() const;
	int obtTIz() const;
	int obtTDe() const;
	int obtCMC() const;
	string toString() const;

	void asgEstado(Estado ne);
	void incCMC();
	void cambiarEstado();

	// Funciones static:
	static void inicializarFilosofos();
	static void inicializarTenedores();

	// Variables static:
	static vector< Filosofo > filosofos;
	static vector< pair< int, bool > > tenedores;
	static int cft; // cantidad de filósofos, tenedores o hilos
	static std::default_random_engine generator;
	static std::uniform_real_distribution<double> distribution;

private:
	static int idg; // identificador global de los filósofos
	int id;
	Estado e;
	int t_iz; // id del tenedor izquierdo que le toca
	int t_de; // id del tenedor derecho que le toca
	int cmc;  // cantidad de minutos comiendo
};

int Filosofo::idg = 0;
int Filosofo::cft = 0;
vector< Filosofo > Filosofo::filosofos;
vector< pair< int, bool > > Filosofo::tenedores; // first == -1, 0..cft-1: -1 indica libre, o quién lo ocupa; second indica marcado (false,true)
std::default_random_engine Filosofo::generator;
std::uniform_real_distribution<double> Filosofo::distribution(0.0, 1.0);

Filosofo::Filosofo()
{
	e = pensando;
	id = idg;
	idg++;
	if (id == 0) {
		t_iz = Filosofo::cft - 1;
		t_de = 0;
	} else {
		t_iz = id - 1;
		t_de = id;
	}
	cmc = 0;
}

Filosofo::~Filosofo()
{
}

int Filosofo::obtId() const
{
	return id;
}

Filosofo::Estado Filosofo::obtEstado() const
{
	return e;
}

int Filosofo::obtTIz() const
{
	return t_iz;
}

int Filosofo::obtTDe() const
{
	return t_de;
}

int Filosofo::obtCMC() const
{
	return cmc;
}

string Filosofo::toString() const
{
	ostringstream s;
	s << "id# " << id << " e = " << e << " t_iz = " << t_iz << " t_de " << t_de << endl;
	return s.str();
}

void Filosofo::asgEstado(Estado ne)
{
	e = ne;
}

void Filosofo::incCMC()
{
	cmc++;
}

void Filosofo::cambiarEstado()
{
	if (e == hambriento) {
		bool yaTieneUno = false;
		if (tenedores[t_iz].first == -1 && ((tenedores[t_iz].second && !yaTieneUno) || (!tenedores[t_iz].second))) { // tenedor izquierdo está desocupado
			tenedores[t_iz].first = id; // agarra el tenedor izquierdo
			yaTieneUno = true;
		}
		if (tenedores[t_de].first == -1 && ((tenedores[t_de].second && !yaTieneUno) || (!tenedores[t_de].second))) { // tenedor derecho está desocupado
			tenedores[t_de].first = id; // agarra el tenedor derecho
			yaTieneUno = true;
		}
		if ((tenedores[t_iz].first == id) && (tenedores[t_de].first == id))
			e = comiendo;
	}
	else if (e == pensando) {
		if (distribution(generator) < 0.5)
			e = hambriento;
	}
	else {
		incCMC();
		if (distribution(generator) < 0.5) { // termina de comer
			tenedores[t_iz].first = -1; // libera el tenedor izquierdo
			tenedores[t_de].first = -1; // libera el tenedor derecho
			if (tenedores[t_iz].second)
			{
				tenedores[t_iz].second = false;
				tenedores[t_de].second = true;
			}
			else if (tenedores[t_de].second)
			{
				tenedores[t_de].second = false;
				tenedores[t_iz].second = true;
			}
			e = pensando;
		}
	}
}

/* FUNCIONES STATIC */

void Filosofo::inicializarFilosofos()
{
	Filosofo::idg = 0;
	filosofos.clear();
	filosofos.resize(Filosofo::cft);
}

void Filosofo::inicializarTenedores()
{
	tenedores.clear();
	tenedores.resize(Filosofo::cft, pair< int, int > (-1,0)); // todos los tenedores empiezan desocupados y desmarcados
}
