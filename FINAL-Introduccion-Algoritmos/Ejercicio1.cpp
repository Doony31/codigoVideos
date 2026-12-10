#include "pch.h"
#include "iostream"
#include "string"

using namespace System;
using namespace std;

struct Producto {
    int codigo;
    string nombre;
};

void mostrarDatos(Producto* arr, int n) {
    if (n == 0) {
        cout << "\nEl arreglo esta vacio.\n";
        return;
    }
    cout << "\n--- DATOS DEL ARREGLO ---\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ") Codigo: " << arr[i].codigo
             << " | Nombre: " << arr[i].nombre << endl;
    }
}

Producto* agregarAlFinal(Producto* arr, int n) {
    Producto* aux = new Producto[n + 1];

    for (int i = 0; i < n; i++) {
        aux[i] = arr[i];
    }

    cout << "\nIngrese codigo (entero): ";
    cin >> aux[n].codigo;
    cin.ignore();
    cout << "Ingrese nombre (string): ";
    getline(cin, aux[n].nombre);

    if (arr != nullptr) {
        delete[] arr;
    }
    return aux;
}

Producto* agregarAlInicio(Producto* arr, int n) {
    Producto* aux = new Producto[n + 1];

    cout << "\nIngrese codigo (entero): ";
    cin >> aux[0].codigo;
    cin.ignore();
    cout << "Ingrese nombre (string): ";
    getline(cin, aux[0].nombre);

    for (int i = 0; i < n; i++) {
        aux[i + 1] = arr[i];
    }

    if (arr != nullptr) {
        delete[] arr;
    }
    return aux;
}

void ordenarAscendente(Producto* arr, int n) {
    if (n < 2) {
        cout << "\nNo hay suficientes datos para ordenar.\n";
        return;
    }

    Producto temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j].codigo > arr[j + 1].codigo) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    cout << "\nArreglo ordenado ascendentemente por codigo.\n";
}

void main() {
    Producto* arreglo = nullptr;
    int n = 0;
    int opcion;

    do {
        system("cls");
        cout << "MENU\n";
        cout << "1. Mostrar datos del arreglo\n";
        cout << "2. Agregar un dato al final\n";
        cout << "3. Agregar un dato al inicio\n";
        cout << "4. Ordenar en forma ascendente en base al campo entero\n";
        cout << "5. Salir\n";
        cout << "Elija una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                mostrarDatos(arreglo, n);
                system("pause>0");
                break;
            case 2:
                arreglo = agregarAlFinal(arreglo, n);
                n++;
                cout << "\nDato agregado al final.\n";
                system("pause>0");
                break;
            case 3:
                arreglo = agregarAlInicio(arreglo, n);
                n++;
                cout << "\nDato agregado al inicio.\n";
                system("pause>0");
                break;
            case 4:
                ordenarAscendente(arreglo, n);
                system("pause>0");
                break;
            case 5:
                cout << "\nSaliendo...\n";
                break;
            default:
                cout << "\nOpcion invalida.\n";
                system("pause>0");
                break;
        }
    } while (opcion != 5);

    if (arreglo != nullptr) {
        delete[] arreglo;
    }
}