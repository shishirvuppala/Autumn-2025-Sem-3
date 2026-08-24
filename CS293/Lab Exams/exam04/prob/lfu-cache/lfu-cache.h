// lfu.h
#ifndef LFU_H
#define LFU_H

#include <iostream>

class ThreeLayerCache {
public:
    ThreeLayerCache(int cap1, int cap2, int cap3, int T1, int T2, int T3);

    // Access the given key: returns the time cost for this access.
    int access(int key);

    // Dump the contents of each layer for inspection (key,freq) in some readable format.
    void dumpLayers(std::ostream& os = std::cout) const;

private:
    // You may add private helper types, methods, data members here.

    // Prevent copying
    ThreeLayerCache(const ThreeLayerCache&) = delete;
    ThreeLayerCache& operator=(const ThreeLayerCache&) = delete;
};

#endif // LFU_H
