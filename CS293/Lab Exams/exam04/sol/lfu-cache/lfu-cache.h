#ifndef LFU_H
#define LFU_H

#include "common.h"

class ThreeLayerCache {
public:
    ThreeLayerCache(int cap1, int cap2, int cap3, int T1, int T2, int T3);
    int access(int key);                           // returns time cost
    void dumpLayers(std::ostream& os = std::cout) const;

private:
    struct Item {
        int key;
        int freq;
    };

    struct Layer {
        int capacity;
        std::unordered_map<int, std::pair<int, std::list<Item>::iterator>> keyMap;
        std::unordered_map<int, std::list<Item>> freqMap;
        int minFreq;

        Layer(int cap = 0) : capacity(cap), minFreq(0) {}

        bool contains(int key) const {
            return keyMap.count(key);
        }

        // find frequency of a key (assumes it exists)
        int freqOf(int key) const {
            return keyMap.at(key).first;
        }

        // increment frequency (LFU)
        void touch(int key) {
            auto [freq, it] = keyMap[key];
            freqMap[freq].erase(it);
            if (freqMap[freq].empty()) {
                freqMap.erase(freq);
                if (minFreq == freq) minFreq++;
            }
            int newFreq = freq + 1;
            freqMap[newFreq].push_front({key, newFreq});
            keyMap[key] = {newFreq, freqMap[newFreq].begin()};
        }

        // insert new key with freq
        void insert(int key, int freq) {
            if (capacity == 0) return;
            if ((int)keyMap.size() >= capacity)
                throw std::runtime_error("layer full - must evict before insert");

            freqMap[freq].push_front({key, freq});
            keyMap[key] = {freq, freqMap[freq].begin()};
            minFreq = std::min(minFreq == 0 ? freq : minFreq, freq);
        }

        // erase key if present
        void erase(int key) {
            if (!contains(key)) return;
            auto [freq, it] = keyMap[key];
            freqMap[freq].erase(it);
            if (freqMap[freq].empty()) {
                freqMap.erase(freq);
                if (minFreq == freq) minFreq++;
            }
            keyMap.erase(key);
        }

        // evict LFU + LRU
        Item evictOne() {
            auto &lst = freqMap[minFreq];
            Item victim = lst.back(); // LRU among minFreq
            lst.pop_back();
            keyMap.erase(victim.key);
            if (lst.empty()) {
                freqMap.erase(minFreq);
                // recompute minFreq if needed
                if (!freqMap.empty())
                    minFreq = freqMap.begin()->first;
                else
                    minFreq = 0;
            }
            return victim;
        }

        bool full() const {
            return (int)keyMap.size() >= capacity;
        }
    };

    Layer L1, L2, L3;
    int T1, T2, T3;

    // helper to promote/demote
    void promoteToL1(int key, int freq);
    void demoteToLower(Layer &from, Layer &to, const Item &victim);

    // search helpers
    bool findInLayer(Layer &L, int key);
};

#endif // LFU_H
