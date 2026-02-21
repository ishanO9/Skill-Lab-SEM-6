#include <bits/stdc++.h>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;
    vector<int> disc, low;
    vector<bool> visited;
    int timer;

    void dfs(int u, int parent, vector<pair<int,int>>& bridges) {
        visited[u] = true;
        disc[u] = low[u] = timer++;

        for (int v : adj[u]) {
            if (v == parent) 
                continue;

            if (!visited[v]) {
                dfs(v, u, bridges);

                // Update low-link value
                low[u] = min(low[u], low[v]);

                // Bridge condition
                if (low[v] > disc[u]) {
                    bridges.push_back({u, v});
                }
            } else {
                // Back edge
                low[u] = min(low[u], disc[v]);
            }
        }
    }

public:
    Graph(int V) : V(V) {
        adj.resize(V);
        disc.resize(V);
        low.resize(V);
        visited.resize(V, false);
        timer = 0;
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<pair<int,int>> findBridges() {
        vector<pair<int,int>> bridges;

        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                dfs(i, -1, bridges);
            }
        }
        return bridges;
    }
};

int main() {
    int V = 5;
    Graph g(V);

    // Example graph
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 0);
    g.addEdge(1, 3);
    g.addEdge(3, 4);

    vector<pair<int,int>> bridges = g.findBridges();

    cout << "Critical Links (Bridges):\n";
    for (auto& e : bridges) {
        cout << e.first << " - " << e.second << "\n";
    }

    return 0;
}