
#include "disco.h"
#include <iostream>
#include <sstream>
#include <string>
#include <chrono>
#include <thread>
#include <random>
#include <limits>

using namespace std;

bool leerNumero(const string& mensaje, long long minimo, long long maximo, long long& valor) {
    string linea;

    while (true) {
        cout << mensaje;

        if (!getline(cin, linea)) return false;

        istringstream entrada(linea);
        char extra;

        if (entrada >> valor && !(entrada >> extra) && valor >= minimo && valor <= maximo) {
            return true;
        }

        cout << "Valor invalido. Intente nuevamente.\n";
    }
}

int main() {
    long long discoMB, bloqueKB, metodo, minimoKB, maximoKB;
    long long limiteKB = numeric_limits<long long>::max() / 1024;

    cout << "Simulador de asignacion de archivos\n";

    if (!leerNumero("Tamano del disco (MB): ", 1, 1048576, discoMB)) return 1;

    long long discoKB = discoMB * 1024;
    long long maxBloque = numeric_limits<int>::max() / 1024;

    if (maxBloque > discoKB) maxBloque = discoKB;

    if (!leerNumero("Tamano del bloque (KB): ", 1, maxBloque, bloqueKB)) return 1;

    while (discoKB / bloqueKB > 1000000) {
        cout << "El simulador admite hasta 1000000 bloques.\n";

        if (!leerNumero("Tamano del bloque (KB): ", 1, maxBloque, bloqueKB)) return 1;
    }

    cout << "\n1. Contigua\n";
    cout << "2. Enlazada\n";
    cout << "3. Indexada\n";

    if (!leerNumero("Metodo de asignacion: ", 1, 3, metodo)) return 1;
    if (!leerNumero("Tamano minimo de archivo (KB): ", 1, limiteKB, minimoKB)) return 1;
    if (!leerNumero("Tamano maximo de archivo (KB): ", minimoKB, limiteKB, maximoKB)) return 1;

    int cantidad = static_cast<int>(discoKB / bloqueKB);

    Disco disco(cantidad, static_cast<int>(bloqueKB * 1024), static_cast<int>(metodo));

    mt19937 generador(random_device{}());
    uniform_int_distribution<long long> tamanos(minimoKB, maximoKB);

    cout << "\nBloques disponibles: " << cantidad << '\n';
    cout << "Espacio sobrante sin bloques: " << discoKB % bloqueKB << " KB\n";
    cout << "Comienza la simulacion.\n";

    auto inicio = chrono::steady_clock::now();

    for (long long segundo = 1; ; segundo++) {
        this_thread::sleep_until(inicio + chrono::seconds(segundo));

        if (segundo >= 30 && (segundo - 30) % 5 == 0) {
            cout << "\nSegundo " << segundo << ": eliminacion\n";
            disco.eliminarArchivo();

            cout << "\nSegundo " << segundo << ": acceso\n";
            disco.accederArchivo();
        }

        if (segundo % 2 == 0) {
            cout << "\nSegundo " << segundo << ": creacion\n";

            if (!disco.crearArchivo(tamanos(generador) * 1024)) break;
        }
    }

    disco.estadisticas();

    return 0;
}
