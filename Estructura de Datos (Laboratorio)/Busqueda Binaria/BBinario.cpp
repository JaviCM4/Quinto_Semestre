#include <iostream>
using namespace std;

/* Javier Isaías Coyoy Marín    202030556 */

int busquedaSecuencial(int arreglo[], int tamanio, int numeroABuscar) {
    int inicio = 0;
    
    for (int i = 0; i < tamanio; i++) {
        if (arreglo[i] == numeroABuscar) {
            cout << arreglo[i] << "=" << numeroABuscar << " Si" << endl;
            return i;
        }
        cout << arreglo[i] << "=" << numeroABuscar << " No" << endl;
    }
    return -1;
}

int main() {
    int arreglo[20] = {1, 4, 7, 10, 15, 21, 27, 30, 33, 35, 39, 40, 48, 52, 63, 77, 81, 94, 100, 118};
    int numeroABuscar = 0;
    cout << endl;

    while (true) {
        cout << "Escriba el Numero a Buscar o escriba 0 para Salir: "; cin >> numeroABuscar;
        cout << endl;

        if (numeroABuscar != 0) {
            int resultado = busquedaSecuencial(arreglo, 20, numeroABuscar);

            if (resultado != -1) {
                cout << endl;
                cout << "-------------------------------------" << endl;
                cout << "Numero Encontrado en la Iteracion: " << (resultado + 1) << endl;
                cout << "-------------------------------------" << endl;
                cout << endl;
            } else {
                cout << endl;
                cout << "-------------------------------------------------" << endl;
                cout << "El Numero ingresado no se encuentra en el Arreglo" << endl;
                cout << "Vuelva a Intentarlo..." << endl;
                cout << "-------------------------------------------------" << endl;
                cout << endl;
            }
        } else {
            break;
        }
    }
    return 0;
}
