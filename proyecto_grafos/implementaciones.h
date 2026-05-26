#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <tuple>
#include <fstream>


using namespace std;

// 1. Matriz de Adyacencia
class GraphMatrix {
private:
    vector<vector<int>> adjMatrix;
    int vertices;
    bool isDirected;
public:
    GraphMatrix(int v, bool directed = false) {
        vertices = v;
        isDirected = directed;
        adjMatrix.resize(v, vector<int>(v, 0));
    }
    void addEdge(int u, int v, int weight = 1) {
        adjMatrix[u][v] = weight;
        if (!isDirected) {
            adjMatrix[v][u] = weight;
        }
    }
    void removeEdge(int u, int v) {
        adjMatrix[u][v] = 0;
        if (!isDirected) {
            adjMatrix[v][u] = 0;
        }
    }
    bool hasEdge(int u, int v) {
        return adjMatrix[u][v] != 0;
    }
    void printGraph() {
        cout << "Matriz de Adyacencia:\n";
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }
    int getVertices() {
        return vertices;
    }
    vector<vector<int>>& getMatrix() {
        return adjMatrix;
    }
};

// 2. Lista de Adyacencia
class GraphList {
private:
    vector<list<pair<int, double>>> adjList;
    int vertices;
    bool isDirected;
public:
    GraphList(int v, bool directed = false) {
        vertices = v;
        isDirected = directed;
        adjList.resize(v);
    }
    void addEdge(int u, int v, double weight = 1.0) {
        adjList[u].push_back({ v, weight });
        if (!isDirected) {
            adjList[v].push_back({ u, weight });
        }
    }
    void removeEdge(int u, int v) {
        adjList[u].remove_if([v](pair<int, double> p) { return p.first == v; });
        if (!isDirected) {
            adjList[v].remove_if([u](pair<int, double> p) { return p.first == u; });
        }
    }
    bool hasEdge(int u, int v) {
        for (auto& p : adjList[u]) {
            if (p.first == v) return true;
        }
        return false;
    }
    void printGraph() {
        cout << "Lista de Adyacencia:\n";
        for (int i = 0; i < vertices; i++) {
            cout << i << ": ";
            for (auto& p : adjList[i]) {
                cout << "(" << p.first << "," << p.second << ") ";
            }
            cout << endl;
        }
    }
    int getVertices() {
        return vertices;
    }
    vector<list<pair<int, double>>>& getList() {
        return adjList;
    }

    tuple<int, int, vector<int>> calcularIslasViales() {
        vector<bool> visited(vertices, false);
        int total_islas = 0;
        vector<int> componente_gigante;

        for (int i = 0; i < vertices; i++) {
            if (!visited[i]) {
                total_islas++;
                vector<int> isla_actual;
                queue<int> q;
                q.push(i);
                visited[i] = true;

                while (!q.empty()) {
                    int nodo_actual = q.front();
                    q.pop();
                    isla_actual.push_back(nodo_actual);

                    for (auto& vecino : adjList[nodo_actual]) {
                        int id_vecino = vecino.first;
                        if (!visited[id_vecino]) {
                            visited[id_vecino] = true;
                            q.push(id_vecino);
                        }
                    }
                }
                if (isla_actual.size() > componente_gigante.size()) {
                    componente_gigante = isla_actual;
                }
            }
        }

        return { total_islas, componente_gigante.size(), componente_gigante };
    }

    void exportarGrafoLimpio(const vector<int>& nodos_validos, const string& nombre_archivo) {
        ofstream archivo(nombre_archivo);
        archivo << "from_id,to_id,distance_m\n";

        for (int u : nodos_validos) {
            for (auto& vecino : adjList[u]) {
                int v = vecino.first;
                double peso = vecino.second;

                if (u < v) {
                    archivo << u << "," << v << "," << peso << "\n";
                }
            }
        }
        archivo.close();
    }
};

// 3. Lista de Aristas
struct Edge {
    int u, v, weight;
    Edge(int u, int v, int weight) : u(u), v(v), weight(weight) {}
};
class EdgeList {
private:
    vector<Edge> edges;
    int vertices;
    bool isDirected;
public:
    EdgeList(int v, bool directed = false) {
        vertices = v;
        isDirected = directed;
    }
    void addEdge(int u, int v, int weight = 1) {
        edges.push_back(Edge(u, v, weight));
        if (!isDirected) {
            edges.push_back(Edge(v, u, weight));
        }
    }
    void printGraph() {
        cout << "Lista de Aristas:\n";
        for (auto& e : edges) {
            cout << e.u << " -> " << e.v << " (peso: " << e.weight << ")\n";
        }
    }
    vector<Edge>& getEdges() {
        return edges;
    }
    int getVertices() {
        return vertices;
    }
};