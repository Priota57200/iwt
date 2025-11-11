
#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

int findParent(int x, vector<int>& parent) {
    if (parent[x] == x) return x;
    return parent[x] = findParent(parent[x], parent);
}
void unionSet(int a, int b, vector<int>& parent, vector<int>& rankv) {
    a = findParent(a, parent);
    b = findParent(b, parent);
    if (a == b) return;
    if (rankv[a] < rankv[b]) parent[a] = b;
    else if (rankv[b] < rankv[a]) parent[b] = a;
    else { parent[b] = a; rankv[a]++; }
}

int main() {
    // nodes: A=0,B=1,C=2,D=3,E=4
    vector<Edge> edges = {
        {0,1,10},{0,2,40},{1,2,25},{1,3,50},{2,3,15},{2,4,30},{3,4,20}
    };
    sort(edges.begin(), edges.end(), [](Edge &a, Edge &b){ return a.w < b.w; });

    int n = 5;
    vector<int> parent(n), rankv(n,0);
    for (int i=0;i<n;i++) parent[i]=i;

    int totalCost = 0;
    cout << "MST Edges:\n";
    for (auto &e : edges) {
        int pu = findParent(e.u, parent);
        int pv = findParent(e.v, parent);
        if (pu != pv) {
            unionSet(pu, pv, parent, rankv);
            totalCost += e.w;
            cout << char('A'+e.u) << " - " << char('A'+e.v) << "  Cost: " << e.w << "\n";
        }
    }
    cout << "Total Minimum Construction Cost = " << totalCost << " Lacs\n";
    return 0;
}
