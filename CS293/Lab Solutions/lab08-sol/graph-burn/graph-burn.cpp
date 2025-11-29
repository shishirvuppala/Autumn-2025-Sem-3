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
    int n = G.n;
    int t = (int)schedule.size();

    std::vector<int> burn_time(n + 1, INT_MAX);
    std::queue<std::pair<int, int>> q;

    for (int i = 0; i < t; ++i) {
        int v = schedule[i];
        if (v < 1 || v > n) return false;
        if (i < burn_time[v]) {
            burn_time[v] = i;      // fire starts at time i (not i+1)
            q.push({v, i});
        }
    }

    while (!q.empty()) {
        auto [u, time_u] = q.front();
        q.pop();
        for (int w : G.adj[u]) {
            if (time_u + 1 < burn_time[w]) {
                burn_time[w] = time_u + 1;
                q.push({w, time_u + 1});
            }
        }
    }

    int max_time = 0;
    for (int i = 1; i <= n; ++i)
        max_time = std::max(max_time, burn_time[i]);

    // ✅ Now correct condition:
    return max_time < t;
}

// ------------------------------------------------------------
// Brute Force Exact Solver (exponential, for small n)
// ------------------------------------------------------------

// Helper: BFS distance matrix
std::vector<std::vector<int>> compute_all_pairs_dist(const Graph& G) {
    int n = G.n;
    std::vector<std::vector<int>> dist(n + 1, std::vector<int>(n + 1, INT_MAX));

    for (int s = 1; s <= n; ++s) {
        std::queue<int> q;
        dist[s][s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int w : G.adj[u]) {
                if (dist[s][w] == INT_MAX) {
                    dist[s][w] = dist[s][u] + 1;
                    q.push(w);
                }
            }
        }
    }
    return dist;
}

bool burns_all(const Graph& G, const std::vector<std::vector<int>>& dist,
               const std::vector<int>& schedule, int t) {
    int n = G.n;
    std::vector<int> best_time(n + 1, INT_MAX);
    for (int i = 0; i < t; ++i) {
        int src = schedule[i];
        for (int v = 1; v <= n; ++v) {
            if (dist[src][v] != INT_MAX)
                best_time[v] = std::min(best_time[v], i + 1 + dist[src][v]);
        }
    }
    int max_time = 0;
    for (int v = 1; v <= n; ++v) max_time = std::max(max_time, best_time[v]);
    return max_time <= t;
}

std::pair<int, std::vector<int>> brute_force_burning(const Graph& G) {
    int n = G.n;
    if (n == 0) return {0, {}};
    auto dist = compute_all_pairs_dist(G);

    // Upper bound: worst case, one vertex per time step
    for (int t = 1; t <= n; ++t) {
        std::vector<int> schedule(t, 1);
        std::vector<int> vertices(n);
        for (int i = 0; i < n; ++i) vertices[i] = i + 1;

        // Enumerate all schedules of length t (n^t possibilities — exponential)
        std::vector<int> best_sched;
        bool found = false;
        std::vector<int> cur(t, 1);
        std::function<void(int)> dfs = [&](int depth) {
            if (found) return;
            if (depth == t) {
                if (burns_all(G, dist, cur, t)) {
                    best_sched = cur;
                    found = true;
                }
                return;
            }
            for (int v = 1; v <= n && !found; ++v) {
                cur[depth] = v;
                dfs(depth + 1);
            }
        };
        dfs(0);
        if (found) return {t, best_sched};
    }

    return {n, std::vector<int>(n, 1)};
}
