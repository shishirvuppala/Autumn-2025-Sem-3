#include "num-min-paths.h"
#include <iostream>

const int mod = 1e9 + 7;

int main(int argc, char** argv)
{
    if (argc > 1)
    {
        if (freopen(argv[1], "r", stdin) == nullptr)
        {
            std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
            return 1;
        }
    }

    int n, m, source;
    std::cin >> n >> m >> source;

    std::vector<std::vector<std::pair<int, int>>> graph(n);

    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        std::cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    std::vector<long long> result = find_num_min_paths(graph, source);

    for (long long x : result)
    {
        std::cout << (x % mod) << " ";
    }
    std::cout << "\n";

    return 0;
}
