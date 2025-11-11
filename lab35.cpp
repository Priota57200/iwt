
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// Structure to store graph edges
struct Edge {
    int u, v, w; // start node, end node, and weight
};

// ---------- Disjoint Set (for Kruskal) ----------
struct DisjointSet {
    vector<int> parent, rank;

    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (x != parent[x])
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unionSet(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            if (rank[rootX] < rank[rootY])
                parent[rootX] = rootY;
            else if (rank[rootX] > rank[rootY])
                parent[rootY] = rootX;
            else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
};

// ---------- Kruskal's Algorithm ----------
void kruskal(int V, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), [](Edge a, Edge b) {
        return a.w < b.w; // sort by weight
    });

    DisjointSet ds(V);
    vector<Edge> result;
    int totalWeight = 0;

    for (auto &e : edges) {
        if (ds.find(e.u) != ds.find(e.v)) {
            ds.unionSet(e.u, e.v);
            result.push_back(e);
            totalWeight += e.w;
        }
    }

    cout << "\n--- Kruskal's Algorithm ---\n";
    for (auto &e : result)
        cout << e.u << " -- " << e.v << " == " << e.w << endl;
    cout << "Total Minimum Cost (MST): " << totalWeight << endl;
}

// ---------- Prim's Algorithm ----------
void prim(int V, vector<vector<int>>& graph) {
    vector<int> key(V, INT_MAX); // store minimum weights
    vector<bool> inMST(V, false);
    vector<int> parent(V, -1);
    key[0] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!inMST[i] && (u == -1 || key[i] < key[u]))
                u = i;

        inMST[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] && !inMST[v] && graph[u][v] < key[v]) {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\n--- Prim's Algorithm ---\n";
    int totalWeight = 0;
    for (int i = 1; i < V; i++) {
        cout << parent[i] << " -- " << i << " == " << graph[i][parent[i]] << endl;
        totalWeight += graph[i][parent[i]];
    }
    cout << "Total Minimum Cost (MST): " << totalWeight << endl;
}

// ---------- Dijkstra's Algorithm ----------
void dijkstra(int V, vector<vector<int>>& graph, int src) {
    vector<int> dist(V, INT_MAX);
    vector<bool> visited(V, false);
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] && !visited[v] && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
        }
    }

    cout << "\n--- Dijkstra's Algorithm ---\n";
    for (int i = 0; i < V; i++)
        cout << "Shortest distance from " << src << " to " << i << " = " << dist[i] << endl;
}

// ---------- MAIN FUNCTION ----------
int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;

    vector<Edge> edges(E);
    vector<vector<int>> graph(V, vector<int>(V, 0));

    cout << "Enter edges (u v w):\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        graph[edges[i].u][edges[i].v] = edges[i].w;
        graph[edges[i].v][edges[i].u] = edges[i].w;
    }

    kruskal(V, edges);
    prim(V, graph);

    int src;
    cout << "\nEnter source vertex for Dijkstra: ";
    cin >> src;
    dijkstra(V, graph, src);

    return 0;
}
