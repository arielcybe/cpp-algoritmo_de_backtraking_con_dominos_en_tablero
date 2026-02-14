#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Definición de la matriz
vector<vector<int>> matriz;

// Función para verificar si una posición está dentro de la matriz y no ocupada por otro domino
bool es_valido(int fila, int columna, int fila_max, int columna_max) {
    return (fila >= 0 && fila < fila_max && columna >= 0 && columna < columna_max && matriz[fila][columna] == -1);
}

// Función para imprimir la matriz
void imprimir_matriz(int fila_max, int columna_max) {
    for (int i = 0; i < fila_max; ++i) {
        for (int j = 0; j < columna_max; ++j) {
            cout << matriz[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

// Función de backtracking para encontrar todas las soluciones
void backtracking(int fila, int columna, int fila_max, int columna_max) {
    if (fila == fila_max) {  // Si llegamos al final de la matriz
        imprimir_matriz(fila_max, columna_max);
        return;
    }

    int siguiente_fila = fila;
    int siguiente_columna = columna + 1;
    if (siguiente_columna == columna_max) {  // Si llegamos al final de la columna, pasamos a la siguiente fila
        siguiente_fila++;
        siguiente_columna = 0;
    }

    if (matriz[fila][columna] == -1) {  // Si la celda actual está vacía
        // Intentar colocar un domino horizontalmente
        if (es_valido(fila, columna, fila_max, columna_max) && es_valido(fila, columna + 1, fila_max, columna_max)) {
            matriz[fila][columna] = matriz[fila][columna + 1] = fila * columna_max + columna;
            backtracking(siguiente_fila, siguiente_columna, fila_max, columna_max);
            matriz[fila][columna] = matriz[fila][columna + 1] = -1;  // Deshacer la colocación del domino
        }
        // Intentar colocar un domino verticalmente
        if (es_valido(fila, columna, fila_max, columna_max) && es_valido(fila + 1, columna, fila_max, columna_max)) {
            matriz[fila][columna] = matriz[fila + 1][columna] = fila * columna_max + columna;
            backtracking(siguiente_fila, siguiente_columna, fila_max, columna_max);
            matriz[fila][columna] = matriz[fila + 1][columna] = -1;  // Deshacer la colocación del domino
        }
    } else {  // Si la celda actual ya está ocupada, pasar a la siguiente
        backtracking(siguiente_fila, siguiente_columna, fila_max, columna_max);
    }
}

// Función principal
int main() {
    int filas, columnas;
    cout << "Ingrese el número de filas: ";
    cin >> filas;
    cout << "Ingrese el número de columnas: ";
    cin >> columnas;

    // Inicializar la matriz con valores "-1"
    matriz.assign(filas, vector<int>(columnas, -1));

    // Llamar a la función de backtracking para encontrar todas las soluciones
    backtracking(0, 0, filas, columnas);

    return 0;
}