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


    // ISLAS VIALES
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
    cout << "Tiempo de limpieza y exportacion: " << duration_export.count() << " segundos\n";

    // RED DE EMERGENCIA MÍNIMA (MST)
    auto start_mst = chrono::high_resolution_clock::now();
    EdgeList grafo_mst(num_nodos, false);

    ifstream archivo_mst("edges_clean.csv");
    string linea_mst;
    getline(archivo_mst, linea_mst);

    while (getline(archivo_mst, linea_mst)) {
        stringstream ss(linea_mst);
        string dato;
        vector<string> fila;

        while (getline(ss, dato, ',')) {
            fila.push_back(dato);
        }

        int from_node = stoi(fila[1]);
        int to_node = stoi(fila[2]);
        double distancia = stod(fila[3]);
        grafo_mst.addEdge(from_node, to_node, distancia);
    }
    archivo_mst.close();

    double distancia_total_m = grafo_mst.calcularKruskalMST();
    double distancia_total_km = distancia_total_m / 1000.0;

    auto end_mst = chrono::high_resolution_clock::now();
    chrono::duration<double> duration_mst = end_mst - start_mst;

    cout << "\n=== RESULTADOS: RED DE EMERGENCIA MINIMA ===" << endl;
    cout << "Distancia total cubierta: " << distancia_total_km << " km." << endl;
    cout << "Tiempo de ejecucion: " << duration_mst.count() << " segundos\n";

    cout << "\nCargando componente gigante limpia para analisis de rutas..." << endl;
    GraphList grafo_limpio(num_nodos, false);

    ifstream archivo_limpio_read("edges_clean.csv");
    getline(archivo_limpio_read, linea); 

    while (getline(archivo_limpio_read, linea)) {
        stringstream ss(linea);
        string dato;
        vector<string> fila;
        while (getline(ss, dato, ',')) {
            fila.push_back(dato);
        }
        int from_node = stoi(fila[1]);
        int to_node = stoi(fila[2]);
        double distancia = stod(fila[3]);
        grafo_limpio.addEdge(from_node, to_node, distancia);
    }
    archivo_limpio_read.close();

    auto start_alcance = chrono::high_resolution_clock::now();

    int nodo_prueba_origen = nodos_limpios[0];
    double limite_distancia = 5000.0; 
    int nodos_alcanzados = grafo_limpio.calcularAlcanceVehicular(nodo_prueba_origen, limite_distancia);

    auto end_alcance = chrono::high_resolution_clock::now();
    chrono::duration<double> duration_alcance = end_alcance - start_alcance;

    cout << "\n=== RESULTADOS: ALCANCE VEHICULAR ===" << endl;
    cout << "Desde el nodo [" << nodo_prueba_origen << "], se alcanzan: " << nodos_alcanzados << " nodos en un radio de 5 km." << endl;
    cout << "Tiempo de ejecucion: " << duration_alcance.count() << " segundos." << endl;


    auto start_diametro = chrono::high_resolution_clock::now();

    double diametro_m = grafo_limpio.calcularDiametroVial();
    double diametro_km = diametro_m / 1000.0;

    auto end_diametro = chrono::high_resolution_clock::now();
    chrono::duration<double> duration_diametro = end_diametro - start_diametro;

    cout << "\n=== RESULTADOS: DIAMETRO VIAL ===" << endl;
    cout << "El diametro de la componente gigante es: " << diametro_km << " km." << endl;
    cout << "Tiempo de ejecucion: " << duration_diametro.count() << " segundos." << endl;

    return 0;
}