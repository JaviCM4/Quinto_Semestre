#include <iostream>
using namespace std;

struct Nodo { 
    int numero;
    Nodo *nodoAnterior;
};

class Pila {
    private:
        Nodo *nodoFinal = NULL;
        int longitud = 0;

    public:
        Pila();
        void ingresar(string contenido);
        void eliminar();
        Nodo* obtenerNodo();
        bool estaVacia();
};

Pila::Pila() {}

void Pila::ingresar(string contenido) {
    if () {

    } else {

    }
}

void Pila::eliminar() {

}

void *Pila::obtenerNodo() {

}

int main() {

    return 0;
}