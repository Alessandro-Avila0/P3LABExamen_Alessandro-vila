#include "Carro.h"

using namespace std;

int** reservarEspacioDelTriangulo(int tamanio);
void generarTrianguloPascal(int** triangulo, int tamanio);
void imprimirTrianguloPascal(int** triangulo, int tamanio);
void liberarMemoriaPascal(int** triangulo, int tamanio);

int** reservarEspacioDelTriangulo(int tamanio) {
    int** triangulo = new int* [tamanio];
    for (int i = 0; i < tamanio; i++) {
        triangulo[i] = new int[i + 1];
    }
    return triangulo;
}

void generarTrianguloPascal(int** triangulo, int tamanio) {
    for (int i = 0; i < tamanio; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                triangulo[i][j] = 1;
            }
            else {
                triangulo[i][j] = triangulo[i - 1][j - 1] + triangulo[i - 1][j];
            }
        }
    }
}

void imprimirTrianguloPascal(int** triangulo, int tamanio) {
    for (int i = 0; i < tamanio; i++) {
        for (int j = 0; j <= i; j++) {
            cout << triangulo[i][j] << " ";
        }
        cout << endl;
    }
}

void liberarMemoriaPascal(int** triangulo, int tamanio) {
    for (int i = 0; i < tamanio; i++) {
        delete[] triangulo[i];
    }
    delete[] triangulo;
}

void Triangulo_Pascal() {
    int filas;
    cout << "Ingrese el numero de filas del Triangulo de Pascal (3-5): ";
    cin >> filas;

    if (filas < 3 || filas > 5) {
        cout << "El numero de filas debe estar entre 3 y 5." << endl;
        return;
    }

    int** triangulo = reservarEspacioDelTriangulo(filas);

    generarTrianguloPascal(triangulo, filas);

    cout << "\n";
    imprimirTrianguloPascal(triangulo, filas);

    liberarMemoriaPascal(triangulo, filas);
}

void Estacionamiento() {

}

void menu() {

	int opcion;

	do
	{
		cout << "\n-----MENU-----"<<endl;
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
                Estacionamiento();

				break;
			}
	} while (opcion!=0);

	cout << "\nHas salido del programa"<<endl;

}

int main()
{
	menu();
}

