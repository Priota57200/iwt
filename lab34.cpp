
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 5; // A=0,B=1,C=2,D=3,E=4
    vector<vector<pair<int,int>>> g(n);
    // add edges (undirected)
    g[0].push_back({1,10}); g[1].push_back({0,10});
    g[0].push_back({2,40}); g[2].push_back({0,40});
    g[1].push_back({2,25}); g[2].push_back({1,25});
    g[1].push_back({3,50}); g[3].push_back({1,50});
    g[2].push_back({3,15}); g[3].push_back({2,15});
    g[2].push_back({4,30}); g[4].push_back({2,30});
    g[3].push_back({4,20}); g[4].push_back({3,20});

    const int INF = 1e9;
    vector<int> dist(n, INF), parent(n, -1);
    dist[0] = 0; // start at A

    // min-heap: pair(distance, node)
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({0,0});

    while (!pq.empty()) {
        auto top = pq.top(); pq.pop();
        int d = top.first;
        int u = top.second;
        if (d > dist[u]) continue; // outdated
        for (auto &edge : g[u]) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    // reconstruct path A->E
    if (dist[4] >= INF) {
        cout << "No path from A to E\n";
        return 0;
    }
    vector<int> path;
    for (int v = 4; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());

    cout << "Shortest Path from A to E: ";
    for (int i=0;i<path.size();i++) {
        cout << char('A' + path[i]);
        if (i+1 < path.size()) cout << " -> ";
    }
    cout << "\nTotal Minimum Cost = " << dist[4] << " Lacs\n";
    return 0;
}
