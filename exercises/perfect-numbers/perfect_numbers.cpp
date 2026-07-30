// NumeroPerfecto.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

int main()
{
	long maxNumero;
	int hilosPorNucleo;
	vector<long> perfectos;

	cout << "Digite el maximo posible numero perfecto: ";
	cin >> maxNumero;
	cout << "Digite la cantidad de hilos por nucleo: ";
	cin >> hilosPorNucleo;

	double inicio = omp_get_wtime();

#pragma omp parallel for num_threads(hilosPorNucleo)
	for (long i = 2; i <= maxNumero; i++)
	{
		if (i % 2 == 0)
		{
			int temp = 0;
#pragma omp parallel for num_threads(hilosPorNucleo)
			for (long j = 1; j <= i / 2; j++)
			{
				if (i % j == 0)
				{
					temp += j;
				}
			}

#pragma omp critical
			if (temp == i)
			{
				perfectos.push_back(i);
			}
		}
	}

	sort(perfectos.begin(), perfectos.end());
	cout << "Lista de numeros perfectos:" << endl;
	for (size_t i = 0; i < perfectos.size(); i++)
	{
		cout << perfectos[i] << ' ';
	}
	cout << endl;

	double fin = omp_get_wtime();
	cout << "El tiempo de ejecucion fue de " << fin - inicio << endl;
}