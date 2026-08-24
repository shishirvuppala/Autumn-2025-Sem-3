#include "num-min-paths.h"
#include <vector>
#include <set>
#include <array>
#include <utility>
#include <cstdint>

const int MOD = 1e9 + 7;

std::vector<long long> find_num_min_paths(std::vector<std::vector<std::pair<int, int>>> &graph, int source)
{
    int n = static_cast<int>(graph.size());
    std::vector<long long> num_min_path(n, 0);
    std::vector<long long> min_dist(n, -1);
    std::multiset<std::array<long long, 3>> m;

    for (auto &edge : graph[source])
    {
        std::array<long long, 3> entry = {
            static_cast<long long>(edge.second),
            static_cast<long long>(source),
            static_cast<long long>(edge.first)};
        m.insert(entry);
    }

    num_min_path[source] = 1;
    min_dist[source] = 0;

    while (!m.empty())
    {
        auto curr = *m.begin();
        m.erase(m.begin());

        long long dist = curr[0];
        long long parent = curr[1];
        long long node = curr[2];

        if (min_dist[node] == -1 || min_dist[node] == dist)
        {
            long long old_dist = min_dist[node];
            min_dist[node] = dist;
            num_min_path[node] = (num_min_path[node] + num_min_path[parent]) % MOD;

            if (old_dist == -1)
            {
                for (auto &next : graph[node])
                {
                    std::array<long long, 3> next_entry = {
                        dist + static_cast<long long>(next.second),
                        node,
                        static_cast<long long>(next.first)};
                    m.insert(next_entry);
                }
            }
        }
    }

    return num_min_path;
}
