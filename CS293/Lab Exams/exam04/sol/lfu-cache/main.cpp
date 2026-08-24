// main.cpp
#include "common.h"
#include "lfu-cache.h"

int main(int argc, char** argv) {
    if (argc > 1) {
        if (freopen(argv[1], "r", stdin) == nullptr) // cin redirects to file argv[1]
        {
            std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
            return 1;
        }
    }
    int cap1, cap2, cap3;
    int T1, T2, T3;
    int N;
    std::cin >> cap1 >> cap2 >> cap3;
    std::cin >> T1 >> T2 >> T3;
    std::cin >> N;
    std::vector<int> keys(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> keys[i];
    }

    ThreeLayerCache cache(cap1, cap2, cap3, T1, T2, T3);
    long long totalTime = 0;
    for (int key : keys) {
        totalTime += cache.access(key);
    }

    std::cout << totalTime << "\n";

    // Optionally print the final cache states
    // cache.dumpLayers();

    return 0;
}
