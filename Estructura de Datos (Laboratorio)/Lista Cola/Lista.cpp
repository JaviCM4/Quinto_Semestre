#include <iostream>
using namespace std;

// Javier Coyoy 202030556

struct Nodo {
    int numero;
    Nodo *nodoSiguiente;
};

/* La gran diferencia radica al Ingresar un nuevo Nodo ya que el Nodo Anterior debe apuntar al nuevo y 
   no viceversa como sucede en la Pila*/

void ingresar(Nodo* &primerNodo, Nodo* &ultimoNodo, int dato, bool primerValor) {

    if (primerValor) {
        ultimoNodo = new Nodo();
        ultimoNodo->numero = dato;
        primerNodo = ultimoNodo;
    } else {
        Nodo *nuevo = new Nodo();
        nuevo->numero = dato;
        ultimoNodo->nodoSiguiente = nuevo;
        ultimoNodo = nuevo;
    }
}

/* En el main se debe agregar ahora dos Nodos guia uno para apuntar al inicio y otro para apuntar al final*/

int main(int argc, char const *argv[]) {
    Nodo *primerNodo, *ultimoNodo, *nodoGuia;
    bool salir = false, primerValor = true;
    int opcion, numeroIngresado;

    while (!salir) {
        cout << "\nSelecciona una Opcion:" << endl;
        cout << "   1. Ingresa un Numero" << endl;
        cout << "   2. Salir" << endl; cin >> opcion;

        if (opcion == 1) {
            cout << "\n----------------------" << endl;
            cout << "Ingresa un Numero: "; cin >> numeroIngresado;
            cout << "----------------------" << endl;
            ingresar(primerNodo, ultimoNodo, numeroIngresado, primerValor);
            primerValor = false;
        } else if (opcion == 2) {
            salir = true;
        } else {
            cout << "\n......................................." << endl;
            cout << "Numero Incorrecto, Intentalo Nuevamente" << endl;
            cout << "***************************************" << endl;
        }
    }

    nodoGuia = primerNodo;

    cout << "\n------------" << endl;
    cout << "La Lista es:" << endl;
    while(nodoGuia != NULL) {
        cout << " -> " << nodoGuia->numero<<endl;
        nodoGuia = nodoGuia->nodoSiguiente;
    }
    cout << "------------" << endl;
    return 0;
}
