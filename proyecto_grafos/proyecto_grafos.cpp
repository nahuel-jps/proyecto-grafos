#include <iostream>
#include "implementaciones.h"
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_set>

using namespace std;

int main() {
    // Objetivo de islas viales
    int num_nodos = 886790;
    GraphList grafo(num_nodos, false);
    ifstream archivo("edges.csv");
    string linea;
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string dato;
        vector<string> fila;

        while (getline(ss, dato, ',')) {
            fila.push_back(dato);
        }

        int from_node = stoi(fila[1]);
        int to_node = stoi(fila[2]);
        double distancia = stod(fila[3]);

        grafo.addEdge(from_node, to_node, distancia);
    }
    archivo.close();

    int max_nodos_isla = 0;
    int total_islas = 0;
    vector<int> nodos_limpios;
    tie(total_islas, max_nodos_isla, nodos_limpios) = grafo.calcularIslasViales();

    cout << "ISLAS VIALES" << endl;
    cout << "Total islas: " << total_islas << endl;
    cout << "Tamano de la componente principal: " << max_nodos_isla << endl;

    // Crear archivo edges_clean.csv
    unordered_set<int> set_nodos_validos(nodos_limpios.begin(), nodos_limpios.end());
    ifstream archivo_original("edges.csv");
    ofstream archivo_limpio("edges_clean.csv");
    string linea_original;

    if (getline(archivo_original, linea_original)) {
        archivo_limpio << linea_original << "\n";
    }
    while (getline(archivo_original, linea_original)) {
        stringstream ss(linea_original);
        string dato;
        vector<string> fila;

        while (getline(ss, dato, ',')) {
            fila.push_back(dato);
        }
        int from_node = stoi(fila[1]);
        int to_node = stoi(fila[2]);

        if (set_nodos_validos.count(from_node) && set_nodos_validos.count(to_node)) {
            archivo_limpio << linea_original << "\n";
        }
    }
    archivo_original.close();
    archivo_limpio.close();

    return 0;
}