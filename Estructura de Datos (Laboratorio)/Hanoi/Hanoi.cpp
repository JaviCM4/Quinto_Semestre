#include <iostream>
#include <string>
#include <time.h>
#include <stdlib.h>
using namespace std;

struct Nodo {
    int numero = 0;
    Nodo *nodoSiguiente;
    Nodo *nodoAnterior;
};

class Lista {
    private:
        Nodo *nodoInicial;
        Nodo *nodoFinal;
        int longitud = 0;

    public:
        Lista();
        void ingresarDato(int numero);
        void eliminar();
        Nodo* obtenerNodoInicial();
        Nodo* obtenerNodoFinal();
        int obtenerLongitud();
        bool estaVacia();
};

Lista::Lista() {}

void Lista::ingresarDato(int numeroAIngresar) {

    if (estaVacia()) {
        nodoFinal = new Nodo();
        nodoFinal->numero = numeroAIngresar;
        nodoInicial = nodoFinal;
    } else {
        Nodo *nuevo = new Nodo();
        nuevo->numero = numeroAIngresar;
        nodoFinal->nodoSiguiente = nuevo;
        nuevo->nodoAnterior = nodoFinal;
        nodoFinal = nuevo;
    }
    longitud++;
}

void Lista::eliminar() {
    if (estaVacia()) {
        cout << "La Lista esta Vacia" << endl;
    } else if (longitud == 1) { 
        nodoInicial = nodoFinal = NULL;
    } else {
        nodoFinal = nodoFinal->nodoAnterior;
        nodoFinal->nodoSiguiente = NULL;
    }
    longitud--;
}

Nodo* Lista::obtenerNodoInicial() {
    return nodoInicial;
}

Nodo* Lista::obtenerNodoFinal() {
    return nodoFinal;
}

int Lista::obtenerLongitud() {
    return longitud; 
}

bool Lista::estaVacia() {
    return longitud == 0;
}

void agregarCirculosAleatoriamente(Lista *fila_1) {
    int arreglo[7] = {1,2,3,4,5,6,7};
    int contador = 7;
    srand(time(NULL));

    while (contador != 0) {
        int num=rand()%7;

        if (arreglo[num] != 0) {
            fila_1->ingresarDato(arreglo[num]);
            arreglo[num] = 0;
            contador--;
        }
    }
}

void mostrarJuego(Lista *fila) {
    if (!fila->estaVacia()) {
        Nodo *actual = fila->obtenerNodoInicial();
        cout << "-> ";

        for (int i = 0; i < 7; i++) {
            if (fila->obtenerLongitud() <= i) {
                cout << "- ";
            } else {
                cout << actual->numero << " ";
                actual = actual->nodoSiguiente;
            }
        }
        cout << endl;
    } else {
        cout << "-> ";
        for (int i = 0; i < 7; i++) {
            cout << "- ";
        }
        cout << endl;
    }
}


int main() {
    Lista *fila_1 = new Lista(), *fila_2 = new Lista(), *fila_3 = new Lista(), *filaAMandar = new Lista(), *filaARecibir = new Lista();
    int filaEmisor = 0, filaReceptor = 0, movimiento = 0;
    bool salir = false;
    agregarCirculosAleatoriamente(fila_1);

    while (!salir) {
        cout << endl;
        mostrarJuego(fila_1);
        mostrarJuego(fila_2);
        mostrarJuego(fila_3);
        cout << endl;
        cout << "Selecciona la Fila donde desea Retirar un Circulo: "; cin >> filaEmisor;
        cout << "Selecciona la Fila donde desea Ingresar: "; cin >> filaReceptor;
    
        if (filaEmisor > 0 && filaEmisor < 4 && filaReceptor > 0 && filaReceptor < 4) {
            if (filaEmisor == 1) {
                filaAMandar = fila_1;
            } else if (filaEmisor == 2) {
                filaAMandar = fila_2;
            } else if (filaEmisor == 3) {
                filaAMandar = fila_3;
            }

            if (filaReceptor == 1) {
                filaARecibir = fila_1;
            } else if (filaReceptor == 2) {
                filaARecibir = fila_2;
            } else if (filaReceptor == 3) {
                filaARecibir = fila_3;
            }
            
            if (filaAMandar != filaARecibir) {

                if (filaAMandar->obtenerLongitud() != 0) {
                    int numeroAMandar = filaAMandar->obtenerNodoFinal()->numero;
                    int numeroAComparar;

                    if (filaARecibir->obtenerLongitud() == 0) {
                        numeroAComparar = 0;
                    } else {
                        numeroAComparar = filaARecibir->obtenerNodoFinal()->numero;
                    }

                    if (filaARecibir->obtenerLongitud() == 0) {
                        filaARecibir->ingresarDato(numeroAMandar);
                        filaAMandar->eliminar();
                        movimiento++;
                    } else {
                        if (numeroAComparar > numeroAMandar) {
                            filaARecibir->ingresarDato(numeroAMandar);
                            filaAMandar->eliminar();
                            movimiento++;
                        } else {
                            cout << "\n---------------------------------------------------" << endl;
                            cout << "No se puede Poner un Disco Grande sobre uno Pequeno" << endl;
                            cout << "---------------------------------------------------" << endl;
                        }
                    }
                } else {
                    cout << "\n-------------------------------" << endl;
                    cout << "La Fila seleccionada esta Vacia" << endl;
                    cout << "-------------------------------" << endl;
                }
            } else {
                cout << "\n-----------------------------------" << endl;
                cout << "No puedes Seleccionar la misma Fila" << endl;
                cout << "-----------------------------------" << endl;
            }
        } else {
            cout << "\n-----------------------------------------------" << endl;
            cout << "El Numero tiene que ser entre el rango de 1 a 3" << endl;
            cout << "-----------------------------------------------" << endl;
        }

        
        if (fila_3->obtenerLongitud() == 7) {
            cout << endl;
            mostrarJuego(fila_1);
            mostrarJuego(fila_2);
            mostrarJuego(fila_3);
            cout << "\n-------------------------" << endl;
            cout << "Ganaste en " << movimiento << " movimientos" << endl;
            cout << "-------------------------" << endl;
            cout << endl;
            salir = true;
        }
    }
    return 0;
}
