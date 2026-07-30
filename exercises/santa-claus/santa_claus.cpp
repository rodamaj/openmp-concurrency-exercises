#include <omp.h>
#include <vector>
#include <iterator>
#include <iostream>
#include <windows.h>

using namespace std;

/**
    Solucion del problema de Santa Claus
 
	@author: Josue Amador
	@author: Ignacio Arroyo
	@version: 1.0
*/

enum especie {RENO, DUENDE}; // Tipo del sujeto esperando en la puerta
enum estado {DESCANSANDO, ATENDIENDO, ACONDICIONANDO, PARTIENDO}; // Estados en los que puede estar Santa

struct Sujeto
{
    especie e; // indica el tipo
};

vector<shared_ptr<Sujeto>> cola;			// cola de sujetos en la puerta
int hilos, cuentaDuendes, cuentaRenos;		// cantidad de hilos y renos
double probRenos, probDuendes, probSantaDescansar, probSantaPartir;	// probabilidades de que llegue un reno o un duente respectivamente
estado santa;

void get_args(char* argv[], int& hilos, double& probRenos, double& probDuendes, double& probSantaDescansar, double& probSantaPartir)
{
	hilos = atoi(argv[1]);							// Cantidad de hilos del programa
	probRenos = strtod(argv[2], NULL);				// Probabilidad con la cual se generan los renos, se recomienda usar 0.2 
	probDuendes = strtod(argv[3], NULL);			// Probabilidad con la cual se generan los duendes, se recomienda 0.5
	probSantaDescansar = strtod(argv[4], NULL);		// Probabilidad con la cual Santa pasa a descansar, se recomienda 0.5	
	probSantaPartir = strtod(argv[5], NULL);		// Probabilidad con la cual Santa pasa a entregar los regalos, se recomienda 0.1 													
}

int main(int argc, char* argv[])
{
	LARGE_INTEGER cicles;				//
	QueryPerformanceCounter(&cicles);	// Generar de numeros aleatorios usando milisegundos
	srand(cicles.QuadPart);				// 

	get_args(argv, hilos, probRenos, probDuendes, probSantaDescansar, probSantaPartir);	// Se pasa por consola los argumentos ya especificados
	santa = DESCANSANDO;

#pragma omp parallel num_threads(hilos) // Seccion paralela
    {
#pragma omp single // Para que solamente una vez se establezca esta inicializacion
		cuentaRenos = 0;

        while (santa != PARTIENDO) // Mientras Santa no haya partido
        {
			int id = omp_get_thread_num(); // ID de cada hilo
#pragma omp single // Para que solamente una vez se establezca esta inicializacion
			cuentaDuendes = 0;
			double tempRenos = ((double)rand() / (RAND_MAX));
			double tempSantaDescansar = ((double)rand() / (RAND_MAX));
			double tempSantaPartir = ((double)rand() / (RAND_MAX));
			double tempDuendes = ((double)rand() / (RAND_MAX));
			shared_ptr<Sujeto> sujeto(new Sujeto());

#pragma omp critical // Usado para que cada hilo haga por separado la verificacion de la condicion de la probabilidad generada
			{
				if (tempDuendes < probDuendes) // Si la probabilidad generada es menor a la pasada por argumento
				{
					cuentaDuendes++;
					sujeto->e = DUENDE;					
					cout << "Ha llegado un nuevo duende a la fila, por medio del hilo " << id << endl;
				}
				else if (tempRenos < probRenos && cuentaRenos < 9) // Si la probabilidad generada es menor a la pasada por argumento
				{
					cuentaRenos++;
					sujeto->e = RENO;
					cout << "Ha llegado un nuevo reno a la fila, por medio del hilo " << id << endl;
				}
			}

#pragma omp critical // Insertar los sujetos uno por uno
			cola.push_back(sujeto);

#pragma omp barrier // Para sincronizar los hilos

#pragma omp master
			{
				if (tempSantaDescansar < probSantaDescansar)
				{
					if (santa == ATENDIENDO)
					{
						santa = DESCANSANDO;
						cout << "Santa esta descansando de nuevo." << endl;
					}
				}
				else if (tempSantaPartir < probSantaPartir)
				{
					if (santa == ACONDICIONANDO)
					{
						santa = PARTIENDO;
						cout << "Santa ha partido a repartir los regalos." << endl;
					}
				}

				if (santa == DESCANSANDO)
				{
					vector<shared_ptr<Sujeto>>::iterator ptr; 

					cout << "Hay " << cuentaRenos << " renos esperando en la calida cabana." << endl;

					if (cuentaDuendes >= 3 && cuentaRenos < 9)
					{
						cout << "Tres duendes estan siendo ayudados por Santa Claus." << endl;
						santa = ATENDIENDO;
						for (ptr = cola.begin(); ptr != cola.end() && cuentaDuendes == 0; ptr++, cuentaDuendes--)
						{
							if ((*ptr)->e == DUENDE)
							{
								cola.erase(ptr); // Borrar los duendes que Santa ya atendio
							}
						}
					}
					else if (cuentaRenos == 9)
					{
						santa = ACONDICIONANDO;
						cout << "Santa ha empezado a acondicionar su trineo." << endl;
					}
				}
			}

#pragma omp barrier // Para sincronizar los hilos
		}
    }

	cin.ignore();
	cin.ignore();
}
