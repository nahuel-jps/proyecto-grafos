#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <tuple>
#include <fstream>
#include <algorithm>
#include <unordered_map>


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
    pair<int, double> encontrarNodoMasLejano(int nodo_origen) {
        vector<double> dist(vertices, 1e18);
        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;

        dist[nodo_origen] = 0.0;
        pq.push({ 0.0, nodo_origen });

        int nodo_mas_lejano = nodo_origen;
        double max_dist = 0.0;

        while (!pq.empty()) {
            auto top = pq.top();
            double d = top.first;
            int u = top.second;
            pq.pop();

            if (d > dist[u]) continue;

            if (d > max_dist) {
                max_dist = d;
                nodo_mas_lejano = u;
            }

            for (auto& vecino : adjList[u]) {
                int v = vecino.first;
                double peso = vecino.second;

                if (d + peso < dist[v]) {
                    dist[v] = d + peso;
                    pq.push({ dist[v], v });
                }
            }
        }
        return { nodo_mas_lejano, max_dist };
    }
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
    int calcularAlcanceVehicular(int nodo_origen, double max_distancia) {
        unordered_map<int, double> dist;
        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;

        dist[nodo_origen] = 0.0;
        pq.push({ 0.0, nodo_origen });
        int nodos_alcanzados = 0;

        while (!pq.empty()) {
            auto top = pq.top();
            double d = top.first;
            int u = top.second;
            pq.pop();

            if (d > dist[u]) continue;

            if (d > max_distancia) continue;

            nodos_alcanzados++;

            for (auto& vecino : adjList[u]) {
                int v = vecino.first;
                double peso = vecino.second;

                if (d + peso <= max_distancia) {
                    if (dist.find(v) == dist.end() || d + peso < dist[v]) {
                        dist[v] = d + peso;
                        pq.push({ dist[v], v });
                    }
                }
            }
        }
        return nodos_alcanzados;
    }

    double calcularDiametroVial() {
        int nodo_inicial = -1;
        for (int i = 0; i < vertices; i++) {
            if (!adjList[i].empty()) {
                nodo_inicial = i;
                break;
            }
        }
        if (nodo_inicial == -1) return 0.0;

        pair<int, double> primer_barrido = encontrarNodoMasLejano(nodo_inicial);
        int nodo_A = primer_barrido.first;

        pair<int, double> segundo_barrido = encontrarNodoMasLejano(nodo_A);
        double diametro_metros = segundo_barrido.second;

        return diametro_metros;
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


class UnionFind {
private:
    vector<int> parent;
    vector<int> rank;

public:
    UnionFind(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);

        if (root_i != root_j) {
            if (rank[root_i] < rank[root_j]) {
                parent[root_i] = root_j;
            }
            else if (rank[root_i] > rank[root_j]) {
                parent[root_j] = root_i;
            }
            else {
                parent[root_j] = root_i;
                rank[root_i]++;
            }
        }
    }
};


// 3. Lista de Aristas
struct Edge {
    int u, v;
    double weight;

    Edge(int u, int v, double weight) : u(u), v(v), weight(weight) {}
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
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
    void addEdge(int u, int v, double weight) {
        edges.push_back(Edge(u, v, weight));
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

    double calcularKruskalMST() {
        double distancia_total_metros = 0.0;
        sort(edges.begin(), edges.end());
        UnionFind uf(vertices);

        for (auto& edge : edges) {
            if (uf.find(edge.u) != uf.find(edge.v)) {
                uf.unite(edge.u, edge.v);
                distancia_total_metros += edge.weight;
            }
        }
        return distancia_total_metros;
    }
};