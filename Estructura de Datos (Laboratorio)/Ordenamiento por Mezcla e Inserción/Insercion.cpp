#include <iostream>
using namespace std;


/* Este método es utlizado para organizar los elementos del arreglo y el modo de realizarlo es que copiamos el valor del numero y el indice
   en una posición determinada, posteriormente procedemos a analizar todos los valores a la izquierda del número actual, si el número anterior
   es mayor al actual procedemos a realizar el cambio entre los dos valores y a restar el indice inicial con el objetivo de seguir analizando
   los valores a la izquierda del número, cuando el indice llega a cero se sale del ciclo y se coloca el valor actual en la posición donde
   haya quedado el indice durante la comparación y esto se realiza hasta finalizar las 10 interaciones.*/
void ordenar(int arreglo[10]) {
    for (int i = 0; i < 10; i++) {
        int indice = i;
        int numeroActual = arreglo[i];

        while (indice > 0 && arreglo[indice - 1] > numeroActual) {
            arreglo[indice] = arreglo[indice - 1];
            indice--;
        }
        arreglo[indice] = numeroActual;
    }
    
}

// Con este método mostramos el arreglo completo al Usuario
void mostrarArreglo(int arreglo[10]) {
    cout << "\n--------------------" << endl;
    cout << "El Arreglo es:" << endl;
    for (int i = 0; i < 10; i++) {
        cout << arreglo[i] << " ";
    
    }
    cout << endl;  
    cout << "--------------------\n";
}

// En el main definimos el arreglo a componer, así como un menú de para poder ordenar y mostrar el arreglo
int main() {
    bool salir = false;
    int arreglo[10] = {3,2,8,1,5,4,10,6,7,9};
    int opcion = 0, numero = 0;
    mostrarArreglo(arreglo);

    while (!salir) { 
        cout << endl;  
        cout << "Seleccione una Opcion:" << endl;
        cout << "   1. Ordenar" << endl;
        cout << "   2. Mostrar" << endl;
        cout << "   3. Salir" << endl; 
        cin >> opcion;

        if (opcion == 1) {
            ordenar(arreglo);
        } else if (opcion == 2) {
            mostrarArreglo(arreglo);  
        } else if (opcion == 3) {
            salir = true;
        } else {
            cout << "\n---------------------------------------" << endl;
            cout << "Numero Incorrecto, Intentalo Nuevamente" << endl;
            cout << "---------------------------------------" << endl;
        }
    }
    return 0;
}
