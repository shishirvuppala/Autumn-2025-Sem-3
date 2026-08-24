// lfu.cpp
#include "lfu-cache.h"
#include "common.h"

// Students to implement all methods and data structures
ThreeLayerCache::ThreeLayerCache(int cap1, int cap2, int cap3, int T1, int T2, int T3) {
    // TODO: initialize your caches & parameters
}

int ThreeLayerCache::access(int key) {
    // TODO: implement the multi-layer access logic:
    // Return the cost for this access.
    return 0;
}

void ThreeLayerCache::dumpLayers(std::ostream& os) const {
    // TODO: print the state of L1, L2, L3 layers: for each layer
    // [ Not needed for evaluation; but may help you in programming]
    //   layer#: capacity=..., contents in order of recency or any order (print key/freq)
    os << "Layer 1: ...\n";
    os << "Layer 2: ...\n";
    os << "Layer 3: ...\n";
}
