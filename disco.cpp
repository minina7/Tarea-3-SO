
#include "disco.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

const int TAM_PUNTERO = 4;

Disco::Disco(int cantidad, int tamBloque, int metodo)
    : bloques(cantidad), tamBloque(tamBloque), metodo(metodo),
      generador(random_device{}()) {
}

int Disco::libres() const {
    int cantidad = 0;
    for (const auto& bloque : bloques) {
        if (bloque.archivo == 0) cantidad++;
    }
    return cantidad;
}

int Disco::mayorHueco() const {
    int actual = 0, mayor = 0;
    for (const auto& bloque : bloques) {
        if (bloque.archivo == 0) {
            actual++;
            mayor = max(mayor, actual);
        } else {
            actual = 0;
        }
    }
    return mayor;
}

int Disco::cantidadHuecos() const {
    int cantidad = 0;
    bool dentro = false;
    for (const auto& bloque : bloques) {
        if (bloque.archivo == 0 && !dentro) cantidad++;
        dentro = bloque.archivo == 0;
    }
    return cantidad;
}

int Disco::buscarContiguos(int cantidad) const {
    int seguidos = 0;
    for (int i = 0; i < static_cast<int>(bloques.size()); i++) {
        if (bloques[i].archivo == 0) seguidos++;
        else seguidos = 0;
        if (seguidos == cantidad) return i - cantidad + 1;
    }
    return -1;
}

vector<int> Disco::buscarLibres(int cantidad) const {
    vector<int> resultado;
    for (int i = 0; i < static_cast<int>(bloques.size()); i++) {
        if (static_cast<int>(resultado.size()) == cantidad) break;
        if (bloques[i].archivo == 0) resultado.push_back(i);
    }
    return resultado;
}

double Disco::fragmentacion() const {
    int disponibles = libres();
    if (disponibles == 0) return 0;
    return 100.0 * (disponibles - mayorHueco()) / disponibles;
}

void Disco::mostrarEstado() const {
    int disponibles = libres();
    int total = static_cast<int>(bloques.size());
    cout << fixed << setprecision(2);
    cout << "Bloques ocupados: " << total - disponibles << "/" << total
         << " | Libres: " << disponibles << '\n';
    cout << "Huecos libres: " << cantidadHuecos()
         << " | Mayor hueco: " << mayorHueco()
         << " | Fragmentacion externa: " << fragmentacion() << "%\n";
}

bool Disco::crearArchivo(long long tamano) {
    int capacidad = tamBloque;
    if (metodo == 2) capacidad -= TAM_PUNTERO;

    long long datos = 1 + (tamano - 1) / capacidad;
    long long indices = 0;
    int punteros = tamBloque / TAM_PUNTERO;

    if (metodo == 3) {
        indices = 1;
        if (datos > punteros) {
            indices += 1 + (datos - punteros - 1) / (punteros - 1);
        }
    }

    if (datos + indices > libres()) {
        cout << "No hay espacio suficiente para el archivo de "
             << tamano / 1024 << " KB.\n";
        cout << "Bloques necesarios: " << datos + indices
             << " | Libres: " << libres() << '\n';
        return false;
    }

    Archivo archivo;
    archivo.id = creados + 1;
    archivo.tamano = tamano;

    if (metodo == 1) {
        int inicio = buscarContiguos(static_cast<int>(datos));
        if (inicio == -1) {
            cout << "No se puede asignar el archivo por fragmentacion externa.\n";
            cout << "Bloques necesarios: " << datos
                 << " | Mayor hueco: " << mayorHueco() << '\n';
            return false;
        }
        for (int i = 0; i < datos; i++) {
            archivo.bloques.push_back(inicio + i);
        }
    } else {
        vector<int> disponibles = buscarLibres(static_cast<int>(datos + indices));

        for (int i = 0; i < indices; i++) {
            archivo.bloquesIndice.push_back(disponibles[i]);
        }

        for (int i = static_cast<int>(indices); i < static_cast<int>(disponibles.size()); i++) {
            archivo.bloques.push_back(disponibles[i]);
        }
    }

    for (int b : archivo.bloques) {
        bloques[b].archivo = archivo.id;
    }

    archivo.inicio = archivo.bloques[0];

    if (metodo == 2) {
        for (size_t i = 0; i + 1 < archivo.bloques.size(); i++) {
            bloques[archivo.bloques[i]].siguiente = archivo.bloques[i + 1];
        }
    }

    if (metodo == 3) {
        archivo.inicio = archivo.bloquesIndice[0];
        size_t posicion = 0;

        for (size_t i = 0; i < archivo.bloquesIndice.size(); i++) {
            int b = archivo.bloquesIndice[i];
            bloques[b].archivo = archivo.id;
            int limite = punteros;

            if (i + 1 < archivo.bloquesIndice.size()) {
                bloques[b].siguiente = archivo.bloquesIndice[i + 1];
                limite--;
            }

            for (int j = 0; j < limite && posicion < archivo.bloques.size(); j++) {
                bloques[b].indices.push_back(archivo.bloques[posicion++]);
            }
        }
    }

    archivos.push_back(archivo);
    creados++;

    cout << "Archivo " << archivo.id << " creado (" << tamano / 1024 << " KB)\n";
    cout << "Bloques de datos: ";

    for (int b : archivo.bloques) cout << b << ' ';
    cout << '\n';

    if (metodo == 3) {
        cout << "Bloques indice: ";
        for (int b : archivo.bloquesIndice) cout << b << ' ';
        cout << '\n';
    }

    mostrarEstado();
    return true;
}

void Disco::eliminarArchivo() {
    if (archivos.empty()) {
        cout << "No hay archivos para eliminar.\n";
        return;
    }

    uniform_int_distribution<size_t> elegir(0, archivos.size() - 1);
    size_t posicion = elegir(generador);
    const Archivo& archivo = archivos[posicion];

    cout << "Archivo " << archivo.id << " eliminado. Bloques liberados: ";

    for (int b : archivo.bloques) {
        bloques[b] = Bloque{};
        cout << b << ' ';
    }

    for (int b : archivo.bloquesIndice) {
        bloques[b] = Bloque{};
        cout << b << ' ';
    }

    cout << '\n';
    archivos.erase(archivos.begin() + posicion);
    eliminados++;
    mostrarEstado();
}

void Disco::accederArchivo() {
    if (archivos.empty()) {
        cout << "No hay archivos para acceder.\n";
        return;
    }

    uniform_int_distribution<size_t> elegir(0, archivos.size() - 1);
    const Archivo& archivo = archivos[elegir(generador)];

    uniform_int_distribution<long long> elegirPosicion(0, archivo.tamano - 1);
    long long posicion = elegirPosicion(generador);

    int capacidad = tamBloque;
    if (metodo == 2) capacidad -= TAM_PUNTERO;

    long long bloqueLogico = posicion / capacidad;
    long long offset = posicion % capacidad;
    int fisico = archivo.inicio;
    int accesos = 1;

    if (metodo == 1) {
        fisico += static_cast<int>(bloqueLogico);
    } else if (metodo == 2) {
        for (long long i = 0; i < bloqueLogico; i++) {
            fisico = bloques[fisico].siguiente;
            accesos++;
        }
    } else {
        long long restante = bloqueLogico;

        while (restante >= static_cast<long long>(bloques[fisico].indices.size())) {
            restante -= bloques[fisico].indices.size();
            fisico = bloques[fisico].siguiente;
            accesos++;
        }

        fisico = bloques[fisico].indices[restante];
        accesos++;
    }

    totalAccesos += accesos;
    consultas++;

    cout << "Acceso al archivo " << archivo.id << '\n';
    cout << "Posicion logica: " << posicion << " bytes\n";
    cout << "Bloque logico: " << bloqueLogico << " | Bloque fisico: " << fisico
         << " | Offset: " << offset << " bytes\n";
    cout << "Direccion fisica: " << static_cast<long long>(fisico) * tamBloque + offset
         << " bytes | Accesos: " << accesos << '\n';

    mostrarEstado();
}

void Disco::estadisticas() const {
    int total = static_cast<int>(bloques.size());
    int ocupados = total - libres();

    long long datos = 0;
    long long indices = 0;
    long long bytes = 0;

    for (const auto& archivo : archivos) {
        datos += archivo.bloques.size();
        indices += archivo.bloquesIndice.size();
        bytes += archivo.tamano;
    }

    cout << "\nEstadisticas finales\n";
    cout << fixed << setprecision(2);
    cout << "Utilizacion del disco: " << 100.0 * ocupados / total << "%\n";
    cout << "Archivos creados: " << creados << '\n';
    cout << "Archivos eliminados: " << eliminados << '\n';
    cout << "Archivos actuales: " << archivos.size() << '\n';
    cout << "Bloques de datos: " << datos << " | Bloques indice: " << indices << '\n';
    cout << "Datos utiles almacenados: " << bytes << " bytes\n";

    mostrarEstado();

    cout << "Consultas realizadas: " << consultas << '\n';
    cout << "Total de accesos: " << totalAccesos << '\n';

    if (consultas > 0) {
        cout << "Promedio de accesos: " << static_cast<double>(totalAccesos) / consultas << '\n';
    } else {
        cout << "Promedio de accesos: N/A\n";
    }
}
