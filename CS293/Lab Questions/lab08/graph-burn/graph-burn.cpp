#include "graph-burn.h"


Graph::Graph(int n) : n(n), adj(n + 1) {}

void Graph::add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

// ------------------------------------------------------------
// BFS-based Verifier
// ------------------------------------------------------------
bool verify_burning(const Graph& G, const std::vector<int>& schedule) {
    return false; // dummy return
}

// ------------------------------------------------------------
// Brute Force Exact Solver (exponential, for small n)
// ------------------------------------------------------------

std::pair<int, std::vector<int>> brute_force_burning(const Graph& G) {
    return {0, {}}; // dummy return
}
