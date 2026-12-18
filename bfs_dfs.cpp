
#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using Graph = std::vector<std::vector<int>>;


void bfs(const Graph& g, int start) {
    std::vector<bool> visited(g.size(), false);
    std::queue<int> q;
    visited[start] = true;          
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        std::cout << u << ' ';
        for (int v : g[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}


void dfs(const Graph& g, int u, std::vector<bool>& visited) {
    visited[u] = true;
    std::cout << u << ' ';
    for (int v : g[u])
        if (!visited[v]) dfs(g, v, visited);
}

int main() {
    int n, e;
    std::cout << "Number of vertices and edges: ";
    if (!(std::cin >> n >> e) || n <= 0 || e < 0) {
        std::cout << "Invalid input\n";
        return 1;
    }

    Graph g(n);
    std::cout << "Enter each edge as: u v (vertices 0 to " << n - 1 << ")\n";
    for (int i = 0; i < e; ++i) {
        int u, v;
        if (!(std::cin >> u >> v) || u < 0 || u >= n || v < 0 || v >= n) {
            std::cout << "Invalid edge\n";
            return 1;
        }
        g[u].push_back(v);
        g[v].push_back(u);          
    }
    for (auto& neighbours : g)      
        std::sort(neighbours.begin(), neighbours.end());

    int start;
    std::cout << "Starting vertex: ";
    if (!(std::cin >> start) || start < 0 || start >= n) {
        std::cout << "Invalid vertex\n";
        return 1;
    }

    std::cout << "\nBFS: ";
    bfs(g, start);

    std::cout << "\nDFS: ";
    std::vector<bool> visited(n, false);
    dfs(g, start, visited);
    std::cout << '\n';
    return 0;
}
