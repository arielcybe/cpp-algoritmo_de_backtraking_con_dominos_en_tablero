#include <iostream>
#include <vector>
#include <cstdbool>

using namespace std;

// Estructura para representar una ficha de dominó
struct Domino {
  int arriba;
  int abajo;
};

// Función para imprimir el tablero
void imprimirTablero(const vector<vector<int>>& tablero) {
  for (const auto& fila : tablero) {
    for (int valor : fila) {
      cout << valor << " ";
    }
    cout << endl;
  }
}

bool verificador(const vector<vector<int>>& tablero, const int &filas, const int &columnas) {
  bool ver1 = false, ver2 = false;
  int cont1 = 0, cont2 = 0;
  int save1 [filas + 1][columnas + 1], save2 [filas + 1][columnas + 1];
  // Relleno de arrays provicionales
  for (int i = 0; i < filas + 1; i++) {
    for (int j = 0; j < columnas + 1; j++) {
      save1 [i][j] = 0;
    }
  }
  for (int i = 0; i < filas + 1; i++) {
    for (int j = 0; j < columnas + 1; j++) {
      save2 [i][j] = 0;
    }
  }
  // Verificar que todas las filas esten cortadas a lo menos una vez
  for(int fila = 0; fila < filas; fila ++) {
    for(int columna = 0; columna < columnas; columna ++) {
      if(tablero [fila][columna] == 1 && tablero [fila][columna + 1] == 1 && save1 [fila][columna] == 0) {
        save1 [fila][columna + 1] = 1;
        cont1++;
        break;
      }
    }
  }
  //
  if(cont1 == columnas - 1) {
    ver1 = true;
  }
  // Verificar que todas las columnas esten cortadas a lo menos una vez
  for(int columna = 0; columna < columnas; columna ++) {
    for(int fila = 0; fila < filas; fila ++) {
      if(tablero [fila][columna] == 2 && tablero [fila + 1][columna] == 2 && save2 [fila][columna] == 0) {
        save2 [fila + 1][columna] = 1;
        cont2++;
        break;
      }
    }
  }
  // 
  if(cont2 == filas - 1) {
    ver2 = true;
  }
  return ver1 && ver2;
}

// Función para llenar el tablero con fichas de dominó
void llenarTablero(vector<vector<int>>& tablero, int fila, int columna, const vector<Domino>& fichas, int &f, int &c) {
  // Verificar si hemos llenado completamente el tablero
  if (fila >= tablero.size()/*&& verificador(tablero, f, c)*/) {
    imprimirTablero(tablero);
    cout << endl;
    return;
  }

  // Verificar si hemos llegado al final de la fila, pasar a la siguiente fila
  if (columna >= tablero[0].size()) {
    llenarTablero(tablero, fila + 1, 0, fichas, f, c);
    return;
  }

  // Verificar si la posición actual está vacía
  if (tablero[fila][columna] == 0) {
    // Probar todas las fichas de dominó en esta posición
    for (const auto& ficha : fichas) {
      if (columna + 1 < tablero[0].size() ) {
        // Colocar la ficha de dominó horizontalmente
        tablero[fila][columna] = ficha.arriba;
        tablero[fila][columna + 1] = ficha.abajo;

        // Llamar recursivamente a la función para la siguiente posición
        llenarTablero(tablero, fila, columna + 1, fichas, f, c);

        // Retroceder (backtrack) y eliminar la ficha colocada
        tablero[fila][columna] = 0;
        tablero[fila][columna + 1] = 0;
      }
      if (fila + 1 < tablero.size()) {
        // Colocar la ficha de dominó verticalmente
        tablero[fila][columna] = ficha.arriba;
        tablero[fila + 1][columna] = ficha.abajo;

        // Llamar recursivamente a la función para la siguiente posición
        llenarTablero(tablero, fila, columna + 1, fichas, f, c);

        // Retroceder (backtrack) y eliminar la ficha colocada
        tablero[fila][columna] = 0;
        tablero[fila + 1][columna] = 0;
      }
    }
  }
    
  else {
    // Llamar recursivamente a la función para la siguiente posición
    llenarTablero(tablero, fila, columna + 1, fichas, f, c);
  }
}

int main() {
  int filas = 1, columnas = 2;
  // Tamaño del tablero
  while(true) {
    cout << "Ingrese cantidad de filas: ";
    cin >> filas;
    cout << "Ingrese cantidad de columnas: ";
    cin >> columnas;
    if(filas*columnas%2 == 0) {
      break;
    }
    else {
      cout << "El tablero debe ser par" << endl;
    }
  }
  // Lista de todas las fichas de dominó posibles
  vector<Domino> fichas;
    fichas.push_back({1, 1});
    fichas.push_back({2, 2});

  // Inicializar el tablero
  vector<vector<int>> tablero(filas, vector<int>(columnas, 0));

  // Llenar el tablero utilizando backtracking
  llenarTablero(tablero, 0, 0, fichas, filas, columnas);
  return 0;
}