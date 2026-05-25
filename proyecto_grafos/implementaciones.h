#include <iostream>
#include <vector>
#include <list>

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
    vector<list<pair<int, int>>> adjList; // {destino, peso}
    int vertices;
    bool isDirected;
public:
    GraphList(int v, bool directed = false) {
        vertices = v;
        isDirected = directed;
        adjList.resize(v);
    }
    void addEdge(int u, int v, int weight = 1) {
        adjList[u].push_back({ v, weight });
        if (!isDirected) {
            adjList[v].push_back({ u, weight });
        }
    }
    void removeEdge(int u, int v) {
        adjList[u].remove_if([v](pair<int, int> p) { return p.first == v; });
        if (!isDirected) {
            adjList[v].remove_if([u](pair<int, int> p) { return p.first == u; });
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
    vector<list<pair<int, int>>>& getList() {
        return adjList;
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