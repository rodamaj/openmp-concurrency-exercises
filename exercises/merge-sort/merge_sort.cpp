// MergeSort.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <omp.h>
#include <vector>
#include <algorithm>
#include <windows.h>

using namespace std;

int main()
{
	int cant;
	int hilos;
	int modulo = 2;
	vector<int> aleatorios;
	vector<vector<int>> subarreglos(0);

	cout << "Digite la cantidad de numeros aleatorios: ";
	cin >> cant;
	cout << "Digite la cantidad de hilos: ";
	cin >> hilos;

	LARGE_INTEGER cicles;
	QueryPerformanceCounter(&cicles); // Generador de aleatorios con milisegundos
	srand(cicles.QuadPart);

	int tamano = cant / hilos;
	double inicio = omp_get_wtime();

#pragma omp parallel num_threads(hilos) private(aleatorios) shared(tamano, subarreglos)
	{
		for (int i = 0; i < tamano; i++)
		{
			QueryPerformanceCounter(&cicles); // Generador de aleatorios con milisegundos
			srand(cicles.QuadPart);
			aleatorios.push_back(rand() % 100);
		}
		sort(aleatorios.begin(), aleatorios.end());
		
#pragma omp critical
		subarreglos.push_back(aleatorios);
		
#pragma omp barrier
		while (tamano < cant)
		{
#pragma omp critical
			if (omp_get_thread_num() % modulo == 0)
			{
				vector<int> temp(tamano * 2);
				merge(subarreglos[0].begin(), subarreglos[0].end(), subarreglos[1].begin(), subarreglos[1].end(), temp.begin());
				subarreglos.erase(subarreglos.begin());
				subarreglos.erase(subarreglos.begin());
				subarreglos.push_back(temp);
			}

#pragma omp barrier
#pragma omp single
			{
				tamano *= 2;
				modulo *= 2;
			}
			
#pragma omp barrier
		}
	}

	cout << "Los aleatorios son: ";
	for (size_t i = 0; i < subarreglos[0].size(); i++)
	{
		cout << subarreglos[0][i] << ' ';
	}
	cout << endl;

	double fin = omp_get_wtime();
	cout << "El tiempo de ejecucion fue de " << fin - inicio << endl;
}