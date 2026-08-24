#include "lfu-cache.h"
#include "common.h"

ThreeLayerCache::ThreeLayerCache(int cap1, int cap2, int cap3, int T1_, int T2_, int T3_)
    : L1(cap1), L2(cap2), L3(cap3), T1(T1_), T2(T2_), T3(T3_) {}

bool ThreeLayerCache::findInLayer(Layer &L, int key) {
    return L.contains(key);
}

void ThreeLayerCache::promoteToL1(int key, int freq) {
    // remove from L2 or L3 if exists there
    L2.erase(key);
    L3.erase(key);

    // increment freq (accessed)
    freq++;

    // insert into L1
    if (L1.full()) {
        Item victim = L1.evictOne();
        demoteToLower(L1, L2, victim);
    }
    L1.insert(key, freq);
}

void ThreeLayerCache::demoteToLower(Layer &from, Layer &to, const Item &victim) {
    if (to.capacity == 0) return;
    if (to.full()) {
        Item lowerVictim = to.evictOne();
        if (&to == &L2)
            demoteToLower(L2, L3, lowerVictim);
        // else if L3 full, drop
    }
    to.insert(victim.key, victim.freq);
}

int ThreeLayerCache::access(int key) {
    int cost = 0;
    int freq = 0;

    if (findInLayer(L1, key)) {
        cost = T1;
        freq = L1.freqOf(key);
        L1.touch(key);
        return cost;
    }
    if (findInLayer(L2, key)) {
        cost = T2;
        freq = L2.freqOf(key);
        promoteToL1(key, freq);
        return cost;
    }
    if (findInLayer(L3, key)) {
        cost = T3;
        freq = L3.freqOf(key);
        promoteToL1(key, freq);
        return cost;
    }

    // miss
    cost = T3;
    freq = 0;
    promoteToL1(key, freq);
    return cost;
}

void ThreeLayerCache::dumpLayers(std::ostream &os) const {
    auto printLayer = [&](const char *name, const Layer &L) {
        os << name << ": ";
        for (const auto &freqList : L.freqMap) {
            for (const auto &it : freqList.second)
                os << "(" << it.key << "," << it.freq << ") ";
        }
        os << "\n";
    };
    printLayer("Layer 1", L1);
    printLayer("Layer 2", L2);
    printLayer("Layer 3", L3);
}
