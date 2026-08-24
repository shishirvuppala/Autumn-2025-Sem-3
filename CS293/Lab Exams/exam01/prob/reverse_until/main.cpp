#include <iostream>
#include <vector>
#include <fstream>

#include "linked-list.h"

// ************************************************************
// DO NOT CHANGE ANYTHING IN THIS FILE
// ************************************************************


int main(int argc, char* argv[]) 
{
    if (argc > 1) 
    {
        if (freopen(argv[1], "r", stdin) == nullptr) 
        {
            std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
            return 1;
        }
    }

    int x, n;
    if (!(std::cin >> x)) return 0;
    if (!(std::cin >> n)) return 0;

    LinkedList list;
    for (int i = 0; i < n; ++i) 
    {
        int v; std::cin >> v;
        list.push_back(v);
    }

    list.reverse_until(x);

    // Print single line: space-separated values (or blank line if empty)
    list.print();
    return 0;
}
