#include <iostream>
#include <string>
using namespace std;

struct Nodo {
    int numero;
    int nivel;
    Nodo* nodoDerecho;
    Nodo* nodoIzquierdo;
};

Nodo* crearNodo(int numero) {
    Nodo* nuevoNodo = new Nodo();
    nuevoNodo->numero = numero;
    nuevoNodo->nivel = 1;
    nuevoNodo->nodoIzquierdo = nullptr;
    nuevoNodo->nodoDerecho = nullptr;
    return nuevoNodo;
}

void imprimir(Nodo* inicial) {
    cout << "Padre: " << inicial->numero << " ->" <<inicial->nivel << endl;

    if (inicial->nodoIzquierdo != nullptr) {
        cout << "Hijo Izquierdo: " << inicial->nodoIzquierdo->numero << " ->" << inicial->nodoIzquierdo->nivel<< endl;
    }
    if (inicial->nodoDerecho != nullptr) {
        cout << "Hijo Derecha: " << inicial->nodoDerecho->numero << " ->" << inicial->nodoDerecho->nivel << endl;
    }
    if (inicial->nodoIzquierdo != nullptr) {
        imprimir(inicial->nodoIzquierdo);
    }
    if (inicial->nodoDerecho != nullptr) {
        imprimir(inicial->nodoDerecho);
    }
    cout << "-------------------------------" << endl;
}

Nodo* buscarNodo(Nodo* inicial, NodoLista* nodosLista, int numero) {
    if (inicial != nullptr) {
        if (inicial->numero == numero) {
            nodosLista->contenido = inicial;
        }
        if (inicial->nodoIzquierdo != nullptr) {
            if (inicial->nodoIzquierdo->numero == numero) {
                nodosLista->contenido = inicial->nodoIzquierdo;
            }
            nodosLista = buscarNodo(inicial->nodoIzquierdo, nodosLista, numero);
        }
        if (inicial->nodoDerecho != nullptr) {
            if (inicial->nodoDerecho->numero == numero) {
                nodosLista->contenido = inicial->nodoDerecho;
            }
            nodosLista = buscarNodo(inicial->nodoIzquierdo, nodosLista, numero);
        }
    }
}

Nodo* buscarNodo(Nodo* inicial, int numero) {
    if (inicial != nullptr) {
        if (inicial->numero == numero) {
            return inicial;
        }
        if (inicial->nodoIzquierdo != nullptr) {
            if (inicial->nodoIzquierdo->numero == numero) {
                return inicial->nodoIzquierdo;
            } else {
                return buscarNodo(inicial->nodoIzquierdo, nodosLista, numero);
            }
        }
        if (inicial->nodoDerecho != nullptr) {
            if (inicial->nodoDerecho->numero == numero) {
                return inicial->nodoDerecho;
            } else {
                return buscarNodo(inicial->nodoIzquierdo, nodosLista, numero);
            }
        }
    }
    return nullptr;
}

int obtenerNivel(Nodo* actual) {
    if (actual == nullptr) {
        return 0;
    }
    return actual->nivel;
}

Nodo* rotacionIzquierda(Nodo* actual) {
    Nodo* temporal = actual->nodoIzquierdo;
    actual->nodoIzquierdo = temporal->nodoDerecho;
    temporal->nodoDerecho = actual;

    actual->nivel = (max(obtenerNivel(actual->nodoDerecho), obtenerNivel(actual->nodoIzquierdo)) + 1);
    temporal->nivel = (max(obtenerNivel(temporal->nodoDerecho), obtenerNivel(temporal->nodoIzquierdo)) + 1);
    return temporal;
}

Nodo* rotacionDerecha(Nodo* actual) {
    Nodo* temporal = actual->nodoDerecho;
    actual->nodoDerecho = temporal->nodoIzquierdo;
    temporal->nodoIzquierdo = actual;

    actual->nivel = (max(obtenerNivel(actual->nodoDerecho), obtenerNivel(actual->nodoIzquierdo)) + 1);
    temporal->nivel = (max(obtenerNivel(temporal->nodoDerecho), obtenerNivel(temporal->nodoIzquierdo)) + 1);
    return temporal;
}

Nodo* rotacionDobleIzquierda(Nodo* actual) {
    Nodo* temporal;
    actual->nodoIzquierdo = rotacionDerecha(actual->nodoIzquierdo);
    temporal = rotacionIzquierda(actual);
    return temporal;
}

Nodo* rotacionDobleDerecha(Nodo* actual) {
    Nodo* temporal;
    actual->nodoDerecho = rotacionIzquierda(actual->nodoDerecho);
    temporal = rotacionDerecha(actual);
    return temporal;
}

Nodo* buscarLugar(Nodo* actual, Nodo* nuevo) {
    if (nuevo->numero < actual->numero) {
        if (actual->nodoIzquierdo == nullptr) {
            actual->nodoIzquierdo = nuevo;
        } else {
            actual->nodoIzquierdo = buscarLugar(actual->nodoIzquierdo, nuevo);

            if ((obtenerNivel(actual->nodoIzquierdo) - obtenerNivel(actual->nodoDerecho)) == 2) {
                if (nuevo->numero < actual->nodoIzquierdo->numero) {
                    actual = rotacionIzquierda(actual);
                } else {
                    actual = rotacionDobleIzquierda(actual);
                }
            }
        }
    } else {
        if (actual->nodoDerecho == nullptr) {
            actual->nodoDerecho = nuevo;
        } else {
            actual->nodoDerecho = buscarLugar(actual->nodoDerecho, nuevo);

            if ((obtenerNivel(actual->nodoDerecho) - obtenerNivel(actual->nodoIzquierdo)) == 2) {
                if (nuevo->numero > actual->nodoDerecho->numero) {
                    actual = rotacionDerecha(actual);
                } else {
                    actual = rotacionDobleDerecha(actual);
                }
            }
        }
    }
    if (actual->nodoIzquierdo == nullptr && actual->nodoDerecho != nullptr) {
        actual->nivel = actual->nodoDerecho->nivel + 1;
    } else if (actual->nodoDerecho == nullptr && actual->nodoIzquierdo != nullptr) {
        actual->nivel = actual->nodoIzquierdo->nivel + 1;
    } else {
        actual->nivel = (max(obtenerNivel(actual->nodoDerecho), obtenerNivel(actual->nodoIzquierdo)) + 1);
    }
    return actual;
}

Nodo* ingresarDato(Nodo* inicial, int numero) {
    if (inicial == nullptr) {
        inicial = crearNodo(numero);
    } else {
        Nodo *nuevo = crearNodo(numero);
        inicial = buscarLugar(inicial, nuevo);
    }
    return inicial;
}

int main() {
    Nodo *inicial = nullptr;

    /*
    inicial = ingresarDato(inicial, 2);
    inicial = ingresarDato(inicial, 1);
    inicial = ingresarDato(inicial, 3);
    inicial = ingresarDato(inicial, 5);
    inicial = ingresarDato(inicial, 7);
    inicial = ingresarDato(inicial, 8);
    */
   
    /*
    inicial = ingresarDato(inicial, 5);
    inicial = ingresarDato(inicial, 3);
    inicial = ingresarDato(inicial, 2);
    inicial = ingresarDato(inicial, 1);
    inicial = ingresarDato(inicial, 7);
    inicial = ingresarDato(inicial, 8);
    */

    inicial = ingresarDato(inicial, 5);
    inicial = ingresarDato(inicial, 2);
    inicial = ingresarDato(inicial, 15);
    inicial = ingresarDato(inicial, 1);
    inicial = ingresarDato(inicial, 4);
    inicial = ingresarDato(inicial, 8);
    inicial = ingresarDato(inicial, 19);
    inicial = ingresarDato(inicial, 3);
    inicial = ingresarDato(inicial, 10);
    inicial = ingresarDato(inicial, 9);

    imprimir(inicial);
    return 0;
}



/*
struct Nodo {
    int numero = 0;
    Nodo* nodoDerecho;
    Nodo* nodoIzquierdo;
    bool usado = false, izquierdoUsado = false, derechoUsado = false;
};

void reciproco(Nodo* inicial, Nodo* nuevo) {

    if (nuevo->numero < inicial->numero) {
        if (!inicial->izquierdoUsado) {
            inicial->nodoIzquierdo = nuevo;
            inicial->izquierdoUsado = true;
        } else {
            reciproco(inicial->nodoIzquierdo, nuevo);
        }
    } else {
        if (!inicial->derechoUsado) {
            inicial->nodoDerecho = nuevo;
            inicial->derechoUsado = true;
        } else {
            reciproco(inicial->nodoDerecho, nuevo);
        }
    }
}

void ingresarNumero(int numero, Nodo* inicial) {

    if (!inicial->usado) {
        inicial->numero = numero;
        inicial->usado = true;
    } else {
        Nodo *nuevo = new Nodo();
        nuevo->numero = numero;
        reciproco(inicial, nuevo);
    }
}

void analizar(Nodo* inicial) {
    int equilibrioIzquierda;
    int equilibrioDerecha;
}

void imprimir(Nodo* inicial) {
    cout << "Padre: " << inicial->numero << endl;

    if (inicial->izquierdoUsado) {
        cout << "Hijo Izquierdo: " << inicial->nodoIzquierdo->numero << endl;
    }
    if (inicial->derechoUsado) {
        cout << "Hijo Derecha: " << inicial->nodoDerecho->numero << endl;
    }
    cout << "-------------------------------" << endl;
    
    if (inicial->izquierdoUsado) {
        if (inicial->nodoIzquierdo->izquierdoUsado || inicial->nodoIzquierdo->derechoUsado) {
            imprimir(inicial->nodoIzquierdo);
        }
    }
    if (inicial->derechoUsado) {
        if (inicial->nodoDerecho->izquierdoUsado || inicial->nodoDerecho->derechoUsado) {
            imprimir(inicial->nodoDerecho);
        }
    }
}

int main() {
    Nodo *inicial = new Nodo();
    ingresarNumero(2, inicial);
    analizar(inicial);
    ingresarNumero(1, inicial);
    analizar(inicial);
    ingresarNumero(3, inicial);
    analizar(inicial);
    ingresarNumero(5, inicial);
    analizar(inicial);
    ingresarNumero(7, inicial);
    analizar(inicial);

    imprimir(inicial);
    return 0;
}
*/