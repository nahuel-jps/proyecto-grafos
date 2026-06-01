#include <iostream>
#include "implementaciones.h"
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <algorithm>
#include <chrono>

using namespace std;

int main() {
    // CARGA DE DATOS CRUDOS
    auto start_carga = chrono::high_resolution_clock::now();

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

    auto end_carga = chrono::high_resolution_clock::now();
    chrono::duration<double> duration_carga = end_carga - start_carga;
    cout << "Tiempo de carga de datos: " << duration_carga.count() << " segundos.\n\n";


    // PROCESAMIENTO ANALÍTICO
    auto start_islas = chrono::high_resolution_clock::now();

    int max_nodos_isla = 0;
    int total_islas = 0;
    vector<int> nodos_limpios;

    tie(total_islas, max_nodos_isla, nodos_limpios) = grafo.calcularIslasViales();

    auto end_islas = chrono::high_resolution_clock::now();
    chrono::duration<double> duration_islas = end_islas - start_islas;

    cout << "=== RESULTADOS: ISLAS VIALES ===" << endl;
    cout << "Total islas: " << total_islas << endl;
    cout << "Tamano de la componente principal: " << max_nodos_isla << endl;
    cout << "Tiempo de ejecucion del algoritmo: " << duration_islas.count() << " segundos.\n\n";


    // EXTRACCIÓN Y LIMPIEZA
    auto start_export = chrono::high_resolution_clock::now();

    unordered_set<int> set_nodos_validos(nodos_limpios.begin(), nodos_limpios.end());
    unordered_set<string> aristas_procesadas;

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
            int min_node = min(from_node, to_node);
            int max_node = max(from_node, to_node);
            string firma_arista = to_string(min_node) + "-" + to_string(max_node);

            if (aristas_procesadas.find(firma_arista) == aristas_procesadas.end()) {
                archivo_limpio << linea_original << "\n";
                aristas_procesadas.insert(firma_arista);
            }
        }
    }

    archivo_original.close();
    archivo_limpio.close();

    auto end_export = chrono::high_resolution_clock::now();
    chrono::duration<double> duration_export = end_export - start_export;
    cout << "Tiempo de limpieza y exportacion: " << duration_export.count() << " segundos.\n";

    // Tiempo total
    chrono::duration<double> duration_total = duration_carga + duration_islas + duration_export;
    cout << "\nTIEMPO TOTAL DE EJECUCION: " << duration_total.count() << " segundos" << endl;

    return 0;
}