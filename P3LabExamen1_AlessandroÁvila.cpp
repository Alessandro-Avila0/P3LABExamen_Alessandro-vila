#include "Carro.h"

#include <iostream>
using namespace std;

void Triangulo_Pascal() {
	int filas;
	cout << "Ingrese el numero de filas del Triángulo de Pascal (3-5): ";
	cin >> filas;

	if (filas < 3 || filas > 5) {
		cout << "El número de filas debe estar entre 3 y 5." << endl;
		return;
	}

}

void menu() {

	int opcion;

	do
	{
		cout << "-----MENU-----"<<endl;
		cout << "0. Salir del programa"<<endl;
		cout << "1. Triangulo de Pascal"<<endl;
		cout << "2. Estacionamiento"<<endl;
		cout << "Elija una opcion: ";
			cin >> opcion;

			switch (opcion)
			{

			case 1:
		
				Triangulo_Pascal();

				break;
			case 2:


				break;
			}
	} while (opcion!=0);

	cout << "\nHas salido del programa"<<endl;

}

int main()
{
	menu();
}

