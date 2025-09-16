#include <iostream>
#include <vector>
#include <limits>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

const int FILAS = 6;
const int COLS = 7;

void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void imprimirTablero(const vector<vector<char>>& b) {
    cout << "\n  1 2 3 4 5 6 7\n";
    for (int i = 0; i < FILAS; ++i) {
        cout << "| ";
        for (int j = 0; j < COLS; ++j) {
            cout << b[i][j] << ' ';
        }
        cout << "|\n";
    }
    cout << "-----------------\n";
}

bool enRango(int r, int c) {
    return r >= 0 && r < FILAS && c >= 0 && c < COLS;
}

bool columnaValida(const vector<vector<char>>& b, int col) {
    if (col < 0 || col >= COLS) return false;
    return b[0][col] == '.';
}

int colocarFicha(vector<vector<char>>& b, int col, char ficha) {
    for (int fila = FILAS - 1; fila >= 0; --fila) {
        if (b[fila][col] == '.') {
            b[fila][col] = ficha;
            return fila;
        }
    }
    return -1;
}

bool hayVictoriaDesde(const vector<vector<char>>& b, int r, int c) {
    char f = b[r][c];
    if (f == '.') return false;

    int dirs[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    for (auto& d : dirs) {
        int dr = d[0], dc = d[1];
        int cuenta = 1;

        int rr = r + dr, cc = c + dc;
        while (enRango(rr, cc) && b[rr][cc] == f) {
            cuenta++;
            rr += dr;
            cc += dc;
        }

        rr = r - dr; cc = c - dc;
        while (enRango(rr, cc) && b[rr][cc] == f) {
            cuenta++;
            rr -= dr;
            cc -= dc;
        }

        if (cuenta >= 4) return true;
    }
    return false;
}

bool tableroLleno(const vector<vector<char>>& b) {
    for (int c = 0; c < COLS; ++c) {
        if (b[0][c] == '.') return false;
    }
    return true;
}

void limpiarEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    vector<vector<char>> board(FILAS, vector<char>(COLS, '.'));
    char jugador = 'X';

    cout << "=== 4 en Linea ===\n";
    cout << "Reglas: Gana quien conecte 4 fichas seguidas (horizontal, vertical o diagonal).\n";
    cout << "Las fichas caen a la posicion mas baja disponible en la columna elegida.\n";

    while (true) {
        limpiarPantalla();
        imprimirTablero(board);
        cout << "Turno del jugador " << jugador << ". Elige columna (1-7): ";

        int colEntrada;
        if (!(cin >> colEntrada)) {
            cout << "Entrada no valida.\n";
            limpiarEntrada();
            continue;
        }

        int col = colEntrada - 1;
        if (!columnaValida(board, col)) {
            cout << "Columna invalida o llena. Pulsa Enter para continuar.\n";
            limpiarEntrada();
            cin.get();
            continue;
        }

        int fila = colocarFicha(board, col, jugador);

        // Mostrar tablero actualizado
        limpiarPantalla();
        imprimirTablero(board);

        if (hayVictoriaDesde(board, fila, col)) {
            cout << "¡Jugador " << jugador << " gana!\n";
            break;
        }

        if (tableroLleno(board)) {
            cout << "Empate. No hay mas movimientos.\n";
            break;
        }

        // Cambiar jugador
        jugador = (jugador == 'X') ? 'O' : 'X';
    }

    cout << "Gracias por jugar.\n";
    return 0;
}

