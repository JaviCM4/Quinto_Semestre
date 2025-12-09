#include <iostream>
#include <string>
using namespace std;

void mensaje(string contenido) {
    cout << "-----------------------------------------" << endl;
    cout << contenido << endl;
    cout << "-----------------------------------------\n" << endl;
}

void mostrarTablero(string matrizAMostrar[7][7], string matrizAComparar[6][6]) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            cout << matrizAMostrar[i][j];
        }
        cout << endl;
    }
}

void marcarBombas(string matrizAMostrar[7][7], string matrizAComparar[6][6]) {
    for (int i = 1; i < 7; i++) {
        for (int j = 1; j < 7; j++) {
            if (matrizAComparar[i - 1][j - 1] == " B ") {
                matrizAMostrar[i][j] = "|B|";
            }
        }
    }
}

bool seEncontraronTodasLasBombas(string matrizAMostrar[7][7], string matrizAComparar[6][6]) {
    int contador = 0, contadorBombas = 0;

    for (int i = 1; i < 7; i++) {
        for (int j = 1; j < 7; j++) {
            if (matrizAMostrar[i][j] == " # ") {
                contador++;
            } else if (matrizAMostrar[i][j] == " M " && matrizAComparar[i - 1][j - 1] == " B ") {
                contadorBombas++;
            }
        }
    }

    if (contador == 8 && contadorBombas == 0) {
        marcarBombas(matrizAMostrar, matrizAComparar);
        mostrarTablero(matrizAMostrar, matrizAComparar);
        cout << endl;
        mensaje("Felicidades, Ganaste");
        return true;
    } else if (contador == 0 && contadorBombas == 8) {
        marcarBombas(matrizAMostrar, matrizAComparar);
        mostrarTablero(matrizAMostrar, matrizAComparar);
        cout << endl;
        mensaje("Felicidades, Ganaste");
        return true;
    } else if ((contador + contadorBombas) == 8) {
        marcarBombas(matrizAMostrar, matrizAComparar);
        mostrarTablero(matrizAMostrar, matrizAComparar);
        cout << endl;
        mensaje("Felicidades, Ganaste");
        return true;
    }
    return false;
}

void iniciarJuego() {
    bool salir = false;
    int fila = 0, columna = 0, opcion = 0, numeroDeBombasMarcadas = 8;
    string matrizAMostrar[7][7] = {{"(0)","(1)","(2)","(3)","(4)","(5)","(6)"},
                                   {"(1)"," # "," # "," # "," # "," # "," # "},
                                   {"(2)"," # "," # "," # "," # "," # "," # "},
                                   {"(3)"," # "," # "," # "," # "," # "," # "},
                                   {"(4)"," # "," # "," # "," # "," # "," # "},
                                   {"(5)"," # "," # "," # "," # "," # "," # "},
                                   {"(6)"," # "," # "," # "," # "," # "," # "}};  
    
    string matrizAComparar[6][6] = {{" 2 "," B "," 1 "," 1 "," 1 "," 1 "},
                                    {" B "," 3 "," 2 "," 2 "," B "," 1 "},
                                    {" 1 "," 2 "," B "," 2 "," 2 "," 2 "},
                                    {" B "," 2 "," 2 "," 2 "," 2 "," B "},
                                    {" 2 "," 2 "," 2 "," B "," 2 "," 1 "},
                                    {" 1 "," B "," 2 "," 1 "," 1 "," 0 "}};  

    while (!salir) {
        mostrarTablero(matrizAMostrar, matrizAComparar);
        cout << "\nSeleccionar una Accion:" << std::endl;
        cout << "   1. Revelar Casilla" << std::endl;
        cout << "   2. Marcar Casilla" << std::endl;
        cout << "   3. Desmarcar Casilla\n"; cin>>opcion;

        if (opcion == 1) {
            cout << "\nEscribe la casilla a (Visualizar):" << std::endl;
            cout << "Fila: "; cin>>fila;
            cout << "Columna: "; cin>>columna;
            cout << endl;

            if (fila > 0 && fila < 7 && columna > 0 && columna < 7) {
                fila--; columna--;

                if (matrizAComparar[fila][columna] == " B " && matrizAMostrar[fila + 1][columna + 1] != " M ") {
                    marcarBombas(matrizAMostrar, matrizAComparar);
                    mostrarTablero(matrizAMostrar, matrizAComparar);
                    cout << endl;
                    mensaje("Perdiste!!!");
                    salir = true;
                } else if (matrizAMostrar[fila + 1][columna + 1] == " M ") {
                    mensaje("No puedes visualizar una Casilla Marcada");
                } else {
                    matrizAMostrar[fila + 1][columna + 1] = matrizAComparar[fila][columna];
                    salir = seEncontraronTodasLasBombas(matrizAMostrar, matrizAComparar);
                }
            } else {
                mensaje("Numero fuera de rango, Intento Nuevamente");
            }
        } else if (opcion == 2) {

            if (numeroDeBombasMarcadas != 0) {
                cout << "\nEscribe la casilla a (Marcar):" << std::endl;
                cout << "Fila: "; cin>>fila;
                cout << "Columna: "; cin>>columna;
                cout << endl;

                if (fila > 0 & fila < 7 & columna > 0 & columna < 7) {
                    
                    if (matrizAMostrar[fila][columna] == " # ") {
                        matrizAMostrar[fila][columna] = " M ";
                        numeroDeBombasMarcadas--;
                        salir = seEncontraronTodasLasBombas(matrizAMostrar, matrizAComparar);
                    } else {
                        mensaje("No puedes Marcar esta Casilla");
                    }
                } else {
                    mensaje("Numero fuera de rango, Intento Nuevamente");
                }
            } else {
                mensaje("No puedes Marcar mas de 8 Bombas");
            }
        } else if (opcion == 3) {
            cout << "\nEscribe la casilla a (Desmarcar):" << endl;
            cout << "Fila: "; cin>>fila;
            cout << "Columna: "; cin>>columna;
            cout << endl;

            if (fila > 0 && fila < 7 && columna > 0 && columna < 7) {
                
                if (matrizAMostrar[fila][columna] == " M ") {
                    matrizAMostrar[fila][columna] = " # ";
                    numeroDeBombasMarcadas++;
                } else {
                    mensaje("No puedes Desmarcar esta Casilla");
                }
            } else {
                mensaje("Numero fuera de rango, Intento Nuevamente");
            }
        } else {
            mensaje("Numero fuera de rango, Intento Nuevamente");
        }
    }
}

int main() {

    int opcion = 0;
    string nombre = "";

    while (opcion != 2) {
        cout << "\nMenu" << endl;
        cout << "   1. Iniciar Juego" << endl;
        cout << "   2. Salir \n"; cin>>opcion;
        cout << endl;

        if (opcion == 1) {
            iniciarJuego();
        } else if (opcion != 2) {
            mensaje("Numero fuera de rango, Intento Nuevamente");
        }
    }

    return 0;
}
