#include "pch.h"
#include "iostream"
#include "conio.h"

#define Arriba 72
#define Abajo 80
#define Derecha 77
#define Izquierda 75

using namespace System;
using namespace std;

void genera_matriz(int matriz[40][40]) {
    for (int i = 0; i < 40; i++) {
        for (int j = 0; j < 40; j++) {
            Console::SetCursorPosition(j, i);
            if (matriz[i][j] == 0) {
                Console::ForegroundColor = ConsoleColor::Black;
                cout << " ";
            }
            else if (matriz[i][j] == 1) {
                Console::ForegroundColor = ConsoleColor::DarkGray;
                cout << char(219);
            }
            else if (matriz[i][j] == 2) {
                Console::ForegroundColor = ConsoleColor::Yellow;
                cout << "P";
            }
            else if (matriz[i][j] == 3) {
                Console::ForegroundColor = ConsoleColor::Green;
                cout << "P";
            }
            else if (matriz[i][j] == 4) {
                Console::ForegroundColor = ConsoleColor::White;
                cout << "1";
            }
            else if (matriz[i][j] == 5) {
                Console::ForegroundColor = ConsoleColor::White;
                cout << "2";
            }
        }
    }
}

void dibujar_personaje(int x, int y) {
    Console::ForegroundColor = ConsoleColor::Blue;
    Console::SetCursorPosition(x, y);     cout << char(219);
    Console::SetCursorPosition(x, y - 1); cout << char(219);
    Console::SetCursorPosition(x, y + 1); cout << char(219);
    Console::SetCursorPosition(x - 1, y); cout << char(219);
    Console::SetCursorPosition(x + 1, y); cout << char(219);
}

void borrar_personaje(int x, int y) {
    Console::SetCursorPosition(x, y);     cout << " ";
    Console::SetCursorPosition(x, y - 1); cout << " ";
    Console::SetCursorPosition(x, y + 1); cout << " ";
    Console::SetCursorPosition(x - 1, y); cout << " ";
    Console::SetCursorPosition(x + 1, y); cout << " ";
}

bool puede_mover(int matriz[40][40], int nx, int ny) {
    // No salirse de los limites del laberinto
    if (nx - 1 < 0 || nx + 1 >= 40 || ny - 1 < 0 || ny + 1 >= 40) {
        return false;
    }

    if (matriz[ny][nx] == 1 || matriz[ny][nx] == 4 || matriz[ny][nx] == 5) return false;
    if (matriz[ny - 1][nx] == 1 || matriz[ny - 1][nx] == 4 || matriz[ny - 1][nx] == 5) return false;
    if (matriz[ny + 1][nx] == 1 || matriz[ny + 1][nx] == 4 || matriz[ny + 1][nx] == 5) return false;
    if (matriz[ny][nx - 1] == 1 || matriz[ny][nx - 1] == 4 || matriz[ny][nx - 1] == 5) return false;
    if (matriz[ny][nx + 1] == 1 || matriz[ny][nx + 1] == 4 || matriz[ny][nx + 1] == 5) return false;

    return true;
}

void mover_personaje(int matriz[40][40], int& x, int& y, char tecla) {
    int nx = x;
    int ny = y;

    if (tecla == Arriba || tecla == 'w' || tecla == 'W') ny--;
    else if (tecla == Abajo || tecla == 's' || tecla == 'S') ny++;
    else if (tecla == Izquierda || tecla == 'a' || tecla == 'A') nx--;
    else if (tecla == Derecha || tecla == 'd' || tecla == 'D') nx++;
    else return;

    if (puede_mover(matriz, nx, ny)) {
        borrar_personaje(x, y);
        x = nx;
        y = ny;
        dibujar_personaje(x, y);
    }
}

void dibujar_enemigo(int ex, int ey) {
    Console::ForegroundColor = ConsoleColor::Red;
    Console::SetCursorPosition(ex, ey);
    cout << char(219) << char(219);
}

void borrar_enemigo(int ex, int ey) {
    Console::SetCursorPosition(ex, ey);
    cout << "  ";
}

void mover_enemigo(int matriz[40][40], int& ex, int& ey, int& dirX) {
    borrar_enemigo(ex, ey);

    if (matriz[ey][ex + dirX] == 1 || matriz[ey][ex + 1 + dirX] == 1) {
        dirX *= -1;
    }
    ex += dirX;

    dibujar_enemigo(ex, ey);
}

bool verificar_colision(int px, int py, int ex, int ey) {
    // ENEMIGO
    if (ey >= py - 1 && ey <= py + 1) {
        if ((ex >= px - 1 && ex <= px + 1) || (ex + 1 >= px - 1 && ex + 1 <= px + 1)) {
            return true;
        }
    }
    return false;
}

int verificar_portal(int matriz[40][40], int px, int py) {
    // PORTAL
    for (int i = py - 1; i <= py + 1; i++) {
        for (int j = px - 1; j <= px + 1; j++) {
            if (matriz[i][j] == 2 || matriz[i][j] == 3) {
                return matriz[i][j];
            }
        }
    }
    return 0;
}

void mostrar_vidas(int vidas) {
    Console::ForegroundColor = ConsoleColor::White;
    Console::SetCursorPosition(43, 2);
    cout << "VIDAS: " << vidas << " ";
    Console::SetCursorPosition(43, 4);
    cout << "Mover: Flechas o WASD";
    Console::SetCursorPosition(43, 6);
    cout << "P Amarillo -> Salida 1";
    Console::SetCursorPosition(43, 7);
    cout << "P Verde    -> Salida 2";
}

void mostrar_ventana(bool gano) {
    if (gano) Console::ForegroundColor = ConsoleColor::Green;
    else Console::ForegroundColor = ConsoleColor::Red;

    for (int i = 16; i <= 22; i++) {
        for (int j = 10; j <= 30; j++) {
            Console::SetCursorPosition(j, i);
            if (i == 16 || i == 22 || j == 10 || j == 30) cout << char(219);
            else cout << " ";
        }
    }

    Console::ForegroundColor = ConsoleColor::White;
    Console::SetCursorPosition(16, 19);
    if (gano) cout << "  GANASTE  ";
    else cout << "  PERDISTE ";
}

void main() {
    Console::SetWindowSize(70, 41);
    Console::Clear();
    Console::CursorVisible = false;

    int mapa[40][40] = {
        {1,1,1,5,5,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4},
        {1,0,0,0,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4},
        {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,2,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,3,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    int pxInicial = 20, pyInicial = 35;
    int px = pxInicial, py = pyInicial;
    int vidas = 3;

    int ex = 18, ey = 29;
    int dirX = 1;

    genera_matriz(mapa);
    dibujar_personaje(px, py);
    dibujar_enemigo(ex, ey);
    mostrar_vidas(vidas);

    while (true) {
        if (kbhit()) {
            char tecla = getch();
            if (tecla == -32 || tecla == 0) {
                tecla = getch();
            }
            mover_personaje(mapa, px, py, tecla);
        }

        mover_enemigo(mapa, ex, ey, dirX);

        int portal = verificar_portal(mapa, px, py);
        if (portal == 2) {
            borrar_personaje(px, py);
            px = 37;
            py = 4;
            dibujar_personaje(px, py);
            mostrar_ventana(true);
            break;
        }
        else if (portal == 3) {
            borrar_personaje(px, py);
            px = 3;
            py = 2;
            dibujar_personaje(px, py);
            mostrar_ventana(true);
            break;
        }

        if (verificar_colision(px, py, ex, ey)) {
            vidas--;
            mostrar_vidas(vidas);
            borrar_personaje(px, py);
            dibujar_enemigo(ex, ey);

            if (vidas == 0) {
                mostrar_ventana(false);
                break;
            }
            else {
                px = pxInicial;
                py = pyInicial;
                dibujar_personaje(px, py);
            }
        }

        _sleep(55);
    }

    system("pause>0");
}