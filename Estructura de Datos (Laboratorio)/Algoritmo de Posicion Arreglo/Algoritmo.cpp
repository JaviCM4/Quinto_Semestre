#include <iostream>
using namespace std;

/* Con esta función nosotros verificamos que la coordenada escrita por el usuario no sobrepase el limite establecido que es la dimensión del
   del arreglo por lo tanto si esta es menor se retorna un true en señal de que todo esta bien, de lo contrario retorna un false y se tienen
   que volver a pedir los datos.*/
bool verificarInformacion(int coordenada, int dimension) {
    if (coordenada < dimension) {
        return true;
    }
    return false;
}

/* Con esta función nosotros recibimos como parametros un arreglo de coordenadas y un arreglo de dimensiones, así como la longitud de los
   arreglos y luego procedemos a utlizar la siguiente formula x + y*xDim + z*yDim*xDim + ... y por medio de un ciclo sumamos y multiplicamos
   los datos de los dos arreglos hasta obtener el resultado final que será la posición del elemento en memoria.*/
int obtenerCoordenada(int coordenada[], int dimensiones[], int numeroDeDimensiones) {
    int total = 0, indice = 0;
    int longitud = numeroDeDimensiones;

    while (indice < longitud) {

        if (indice == 0) {
            // Este esta primera parte obtenemos el valor inicial de la coordenada el cual se multiplica por 1 y se guardar en el total
            total = coordenada[indice] * 1;       
            indice++;
        } else {
            /* En esta segunda parte del if obtenermos el valor siguiente de la coordenada, luego le restamos uno al indice actual y por medio
               de un ciclo for multiplicamos esa coordenada actual con el número de dimensiones que se encuentra a la izquierda del indice 
               seleccionado al finalizar el ciclo se suma este resultado con el total y se convierte en la posición de la coordenada en memoria.*/
            int valorActual = coordenada[indice];

            for (int i = (indice - 1); i >= 0; i--) {
                valorActual *= dimensiones[i];
            }
            total += valorActual;
            indice++;
        }
    }
    return total;
}

int main() {
    int opcion = 0, numeroDeDimensiones = 0;
    bool salir = false;

    cout << endl;
    while (!salir) {
        cout << "Seleccione una Opcion:" << endl;
        cout << "   1. Buscar Coordenada" << endl;
        cout << "   2. Salir" << endl; 
        cin >> opcion;

        if (opcion == 1) {
            // Aqui pedimos las N Dimensiones que el Usuario va a Ingresar
            cout << "\nEscriba Numero de Dimensiones a Ingresar: "; cin >> numeroDeDimensiones;
            cout << endl;
            cout << "La coordenada y las dimensiones debe Ingresarse de Izquierda a Derecha (i,j,...,n)" << endl;
            cout << endl;
            int coordenadas[numeroDeDimensiones];
            int dimensiones[numeroDeDimensiones];
            int coordenada = 0, dimension = 0, indice = 0;

            // Por medio de este ciclo while llenamos cada uno de los arreglos con la información proporcionada por el usuario
            while (indice < numeroDeDimensiones) {
                cout << " - Ingrese la Coordenada (" << (indice + 1) << "): "; cin >> coordenada;
                cout << " - Ingrese la Dimension de la Coordenada (" << (indice + 1) << "): "; cin >> dimension;

                if (verificarInformacion(coordenada, dimension)) {
                    coordenadas[indice] = coordenada;
                    dimensiones[indice] = dimension;
                    cout << endl;
                    indice++;
                } else {
                    cout << "\n---------------------------------------------------------" << endl;
                    cout << "La Coordenada es mayor a la Dimension, Intento Nuevamente" << endl;
                    cout << "---------------------------------------------------------\n" << endl;
                }
            }
            /* Si todo esta bien se sale del ciclo anterior si se llama a la siguiente función
               obtenerCoordenadas a la cual se le pasa como parametros 2 arreglos uno con las coordenadas y el
               otro con las dimensiones.*/
            int total = obtenerCoordenada(coordenadas, dimensiones, numeroDeDimensiones);
            cout << "------------------------------" << endl;
            cout << "El Posicion en Memoria es: " << total << endl;
            cout << "------------------------------\n" << endl;
        } else if (opcion == 2) { 
            salir = true;
        } else {
            cout << "\n---------------------------------------" << endl;
            cout << "Numero Incorrecto, Intentalo Nuevamente" << endl;
            cout << "---------------------------------------\n" << endl;
        }
    }
    return 0;
}
