// ConsoleApplication3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <omp.h>
#include <chrono>
#include <cstdlib>
#include <algorithm>

using namespace std;

double calcularPi(unsigned long long totalDeSaltos, int hilos) {

	int saltosEnCirculo = 0;
	double x, y;

	unsigned semilla = static_cast<unsigned>(
		chrono::high_resolution_clock::now().time_since_epoch().count());
	srand(semilla); // Generador de aleatorios con el reloj de C++ estándar

	double inicio = omp_get_wtime();
#pragma omp parallel for num_threads(hilos)
	for (int i = 0; i <= totalDeSaltos; i++) 
	{
		x = (double(rand()) / double(RAND_MAX)) * 2 - 1;
		y = (double(rand()) / double(RAND_MAX)) * 2 - 1;
		/*cout << "x = " << x << endl;
		cout << "y = " << y << endl;*/

#pragma omp critical
		if ((x*x + y*y) <= 1) 
		{
			saltosEnCirculo++;
		}
	}
	double final = omp_get_wtime();

	cout << endl << "El tiempo transcurrido es " << final - inicio << endl;

	return 4.0 * (double)saltosEnCirculo / (double)totalDeSaltos;
}

int main()
{
	unsigned long long saltos;
	int hilos;

	cout << "Digite la cantidad de saltos: ";
	cin >> saltos;
	cout << "Digite la cantidad de hilos: ";
	cin >> hilos;

	cout << "Aproximacion de Pi: " << calcularPi(saltos, hilos) << endl;
}
