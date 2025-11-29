#include "bfs.h"

std::unordered_map<int, int> bfs(const Graph &g, int x)
{
    std::unordered_map<int, int> parent;
    std::vector<bool> visited(g.V, false);
    std::queue<int> q;

    q.push(x);
    visited[x] = true;
    parent[x] = -1;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        for (int neighbor : g.adj[node])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                parent[neighbor] = node;
                q.push(neighbor);
            }
        }
    }

    return parent;
}

// Helper function: shortest path between two nodes
static std::vector<int> shortest_path_between(const Graph &g, int src, int dest)
{
    std::vector<bool> visited(g.V, false);
    std::vector<int> parent(g.V, -1);
    std::queue<int> q;

    visited[src] = true;
    q.push(src);

    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        if (node == dest)
            break;

        for (int neighbor : g.adj[node])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                parent[neighbor] = node;
                q.push(neighbor);
            }
        }
    }

    // Reconstruct path from dest to src
    std::vector<int> path;
    for (int cur = dest; cur != -1; cur = parent[cur])
    {
        path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<int> shortest_walk(const Graph &g, const std::vector<int> &stations)
{
    std::vector<int> full_path;
    if (stations.empty())
        return full_path;

    full_path.push_back(stations[0]);

    for (size_t i = 1; i < stations.size(); ++i)
    {
        std::vector<int> segment = shortest_path_between(g, stations[i - 1], stations[i]);
        if (segment.size() > 1)
        {
            // Avoid repeating the starting node of each segment
            full_path.insert(full_path.end(), segment.begin() + 1, segment.end());
        }
    }

    return full_path;
}
