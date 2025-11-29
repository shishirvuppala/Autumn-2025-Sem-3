#include "isHeap.h"


// TODO : Implement the function isMaxHeap

bool isMaxHeap(const std::vector<int>& data)
{
    int n = (int)data.size();
    for (int i = 0; i <= (n - 2) / 2; ++i)
    {
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && data[i] < data[l]) return  false;
        if (r < n && data[i] < data[r]) return false;
    }
    return true;
}