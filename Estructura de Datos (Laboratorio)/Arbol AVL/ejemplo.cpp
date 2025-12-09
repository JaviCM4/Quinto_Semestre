#include <iostream>
#include <string>
using namespace std;

void analizarCadena(string u) {
    cout << u << endl;
}

int main() {
    string cadena = "((p v q) -> r)";
    string sumaCaracteres = "";
    int contadorParentesis = 0;
    int contador = 0;
    int indice = 0;

    while (contador != 2) {
        contadorParentesis = 0;

        for (int i = indice; i < cadena.size(); i++) {

            if (cadena[i] == '(') {
                contadorParentesis++;
                if (contadorParentesis == 1) {
                    indice = i + 1;
                }
                sumaCaracteres += cadena[i];
            } else if (cadena[i] == ')') {
                contadorParentesis--;
                sumaCaracteres += cadena[i];

                if (contadorParentesis == 0) {
                    analizarCadena(sumaCaracteres);
                    sumaCaracteres = "";
                    contador++;
                    break;
                }
            } else {
                sumaCaracteres += cadena[i];
            }
        }
    }
    cout << endl;
    return 1;
}