#include "Carro.h"
#include <vector>
#include <iomanip>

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
    int tamanio_estacio;
    cout << "Ingrese el tamanio del estacionamiento (mayor a 3): ";
    cin >> tamanio_estacio;
    if (tamanio_estacio<=3) {
        cout << "tamanio invalido de estacionamiento";
        return;
    }

    Carro*** estacionamiento = new Carro * *[tamanio_estacio];
    for (int i = 0; i < tamanio_estacio; i++) {
        estacionamiento[i] = new Carro * [tamanio_estacio];
        for (int j = 0; j < tamanio_estacio; j++) {
            estacionamiento[i][j] = nullptr;
        }
    }

    vector<Carro*> carros_creados; 
    srand(time(0));

    string tipos[] = { "Sedan", "Eltronico", "Ford", "Tesla", "Deportivo" };
    string colores[] = { "Amarillo", "Rojo", "Azul", "Purpura", "Blanco", "Negro" };

    int numCarrosInicial = 5 + rand() % 11;
    for (int i = 0; i < numCarrosInicial; i++) {
        string tipo = tipos[rand() % 5];
        string color = colores[rand() % 6];
        float saldo = 10.0f + (rand() % 91);

        Carro* nuevoCarro = new Carro(tipo, color, saldo);
        nuevoCarro->setPagado(rand() % 2 == 0);

        int x, y;
        int intentos = 0;
        do {
            x = rand() % tamanio_estacio;
            y = rand() % tamanio_estacio;
            intentos++;
            if (intentos > tamanio_estacio * tamanio_estacio * 2) break;
        } while (estacionamiento[x][y] != nullptr);

        if (estacionamiento[x][y] == nullptr) {
            nuevoCarro->setPosicion(x, y);
            estacionamiento[x][y] = nuevoCarro;
            carros_creados.push_back(nuevoCarro);
        }
        else {
            delete nuevoCarro; 
        }
    }
    int opcion2;
    do
    {
        cout << "\n---Estacionamiento---\n";
        for (int i = 0; i < tamanio_estacio; i++) {
            for (int j = 0; j < tamanio_estacio; j++) {
                if (estacionamiento[i][j] == nullptr) {
                    cout << setw(3) << "-";
                }
                else {
                    cout << setw(3) << estacionamiento[i][j]->representacion();
                }
            }
            cout << endl;
        }

        cout << "\n-----Opciones-----"<<endl;
        cout << "1. Nuevo Carro" << endl;
        cout << "2. Ingresar carro al estacionamiento" << endl;
        cout << "3. Sacar carro del estacionamiento" << endl;
        cout << "4. Ver carros creados sin ingresar" << endl;
        cout << "5. Salir" << endl;
        cout << "Selecciones una opcion: ";
        cin >> opcion2;


        switch (opcion2) {
        case 1: {
            string tipo, color;
            float saldo;

            cout << "Ingrese tipo de carro: ";
            cin>>tipo;
            cout << "Ingrese color del carro: ";
            cin>>color;
            cout << "Ingrese saldo del carro: ";
            cin >> saldo;

            Carro* nuevoCarro = new Carro(tipo, color, saldo);
            carros_creados.push_back(nuevoCarro);
            cout << "Carro creado y listo para ingresar.\n";
            break;
        }

        case 2: {
            vector<Carro*> carrosSinIngresar;

            for (Carro* carro : carros_creados) {
                if (carro->getX() == -1 && carro->getY() == -1) {
                    carrosSinIngresar.push_back(carro);
                }
            }

            if (carrosSinIngresar.empty()) {
                cout << "No hay carros para ingresar.\n";
                break;
            }

            cout << "\nCarros disponibles para ingresar:\n";
            for (int i = 0; i < carrosSinIngresar.size(); i++) {
                cout << i + 1 << ". ";
                carrosSinIngresar[i]->mostrarInfo();
                cout << endl;
            }

            int seleccion;
            cout << "Seleccione el numero del carro para ingresar: \n";
            cin >> seleccion;

            if (seleccion < 1 || seleccion > carrosSinIngresar.size()) {
                cout << "Seleccion invalida.\n";
                break;
            }

            bool espacioEncontrado = false;
            int posX = -1, posY = -1;

            for (int i = 0; i < tamanio_estacio && !espacioEncontrado; i++) {
                for (int j = 0; j < tamanio_estacio && !espacioEncontrado; j++) {
                    if (estacionamiento[i][j] == nullptr) {
                        posX = i;
                        posY = j;
                        espacioEncontrado = true;
                    }
                }
            }

            if (!espacioEncontrado) {
                cout << "No hay espacio disponible en el estacionamiento.\n";
                break;
            }

            carrosSinIngresar[seleccion - 1]->ingresarCarro(posX, posY);
            estacionamiento[posX][posY] = carrosSinIngresar[seleccion - 1];
            cout << "\nCarro ingresado en la posición (" << posX << ", " << posY << ")\n";
            break;
        }

        case 3: {
            
            int fila, columna;
            cout << "Ingrese fila del carro a sacar: ";
            cin >> fila;
            cout << "Ingrese columna del carro a sacar: ";
            cin >> columna;

            if (fila < 0 || fila >= tamanio_estacio || columna < 0 || columna >= tamanio_estacio) {
                cout << "Posición inválida.\n";
                break;
            }
            if (estacionamiento[fila][columna] == nullptr) {
                cout << "No hay carro en esa posición.\n";
                break;
            }

            Carro* carro = estacionamiento[fila][columna];
            cout << "Carro encontrado: Tipo " << carro->getTipo()
                << ", Color " << carro->getColor()
                << ", Saldo: " << carro->getSaldo()
                << ", Pago: " << (carro->getPagado() ? "Si" : "No") << endl;

            if (!carro->getPagado()) {
                char respuesta;
                cout << "El carro debe pagar antes de salir.\n";
                cout << "Desea pagar ahora? (s/n): ";
                cin >> respuesta;

                if (respuesta == 's' || respuesta == 'S') {
                    if (carro->pagar()) {
                        cout << "Pago realizado con exito.\n";
                    }
                    else {
                        cout << "No se pudo realizar el pago. Saldo insuficiente.\n";
                        break;
                    }
                }
                else {
                    cout << "El carro no puede salir sin pagar.\n";
                    break;
                }
            }
            carro->retirarCarro();
            estacionamiento[fila][columna] = nullptr;
            cout << "Carro retirado del estacionamiento";
            break;
        }

        case 4:

            vector<Carro*> carrosSinIngresar;

            for (Carro* carro : carros_creados) {
                if (carro->getX() == -1 && carro->getY() == -1) {
                    carrosSinIngresar.push_back(carro);
                }
            }
            if (carrosSinIngresar.empty()) {
                cout << "No hay carros creados sin ingresar.\n";
            }
            else {
                cout << "Carros creados sin ingresar:\n";
                for (int i = 0; i < carrosSinIngresar.size(); i++) {
                    cout << i + 1 << ". ";
                    carrosSinIngresar[i]->mostrarInfo();
                    cout << endl;
                }
            }

            break;
        }


    } while (opcion2!=5);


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

