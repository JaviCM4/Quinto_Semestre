#include <iostream>
using namespace std;

/* Este método se especializa en unir cada una de las partes del arreglo que fueron separadas previamente, y lo hace creando dos arreglos
   los cuales guardarán cada uno de los lados de la división luego por medio de una comparación procederán a ordenar los datos en el arreglo
   original, por ultimo si uno de los 2 subarreglos llega a su limite se sale del ciclo while y se procede a copiar los datos del suarreglo
   restante hasta que este también llegue a su limite de este modo nos aseguramos que todos los valores queden ordenados.*/
void unir(int arreglo[10], int inicio, int mitad, int final) {
    int contadorIzq = 0, contadorDer = 0, indice = inicio;

    int indiceIzquierda = mitad - inicio + 1;
    int indiceDerecha = final - mitad;

    int arregloIzq[indiceIzquierda];
    int arregloDer[indiceDerecha];

    // Aqui se le asigna a cada uno de los subarreglos los valores de cada lado de la división para su posterior comparación.
    for (int i = 0; i < indiceIzquierda; i++) {
        arregloIzq[i] = arreglo[inicio + i];
    }
    for (int i = 0; i < indiceDerecha; i++) {
        arregloDer[i] = arreglo[mitad + 1 + i];
    }

    // En este ciclo se hace la comparación entre valores para ir componiendo el arreglo y que todos los valores esten ordenados.
    while (contadorIzq < indiceIzquierda && contadorDer < indiceDerecha) {
        if (arregloIzq[contadorIzq] <= arregloDer[contadorDer]) {
            arreglo[indice] = arregloIzq[contadorIzq];
            contadorIzq++;
        } else {
            arreglo[indice] = arregloDer[contadorDer];
            contadorDer++;
        }
        indice++;
    }

    // Estos dos ciclos terminan de copiar sus valores al arreglo original cuando uno de los dos extremos termina primero en el ciclo anterior.
    while (contadorDer < indiceDerecha) {
        arreglo[indice] = arregloDer[contadorDer];
        contadorDer++;
        indice++;
    }
    while (contadorIzq < indiceIzquierda) {
        arreglo[indice] = arregloIzq[contadorDer];
        contadorIzq++;
        indice++;
    }
}   

/* Para este método recursivo hay que tener en cuenta que el que va realizar todo el trabajo de dividir el arreglo será la invocación (1) ya que
   cuando termina de dividir y regresa a la invocación anterior la invocación (2) siempre va tener el valor inicial mayor que el final lo que 
   quiere decir que nunca entrará al (if) a menos que se encuentre en el método donde se divido la primera vez, en ese caso si se vuelve a llamar
   a si misma y ya la invocación (1) se encarga de dividir la otra parte del arreglo, y cada vez que se termina de dividir se procede a unir y 
   ordenar cada uno de las partes para obtener el arreglo ordenado. */
void dividir(int arreglo[10], int inicio, int final) {
    int opcion = 0;

    if (inicio < final) {
        int mitad = inicio + (final - inicio) / 2;

        dividir(arreglo, inicio, mitad); // (1)
        dividir(arreglo, mitad + 1, final); // (2)
        unir(arreglo, inicio, mitad, final);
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
    int arreglo[10] = {2,3,8,1,5,4,10,6,7,9};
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
            dividir(arreglo, 0, 9);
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
