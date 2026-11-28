
#ifndef DISCO_H
#define DISCO_H

#include <vector>
#include <random>
#include <string>

struct Bloque {
    int archivo = 0;
    int siguiente = -1;
    std::vector<int> indices;
};

struct Archivo {
    int id;
    long long tamano;
    int inicio;
    std::vector<int> bloques;
    std::vector<int> bloquesIndice;
};

class Disco {
private:
    std::vector<Bloque> bloques;
    std::vector<Archivo> archivos;
    int tamBloque;
    int metodo;
    int creados = 0;
    int eliminados = 0;
    long long totalAccesos = 0;
    long long consultas = 0;
    std::mt19937 generador;

    int libres() const;
    int mayorHueco() const;
    int cantidadHuecos() const;
    int buscarContiguos(int cantidad) const;
    std::vector<int> buscarLibres(int cantidad) const;
    double fragmentacion() const;
    void mostrarEstado() const;

public:
    Disco(int cantidad, int tamBloque, int metodo);
    bool crearArchivo(long long tamano);
    void eliminarArchivo();
    void accederArchivo();
    void estadisticas() const;
};

#endif
