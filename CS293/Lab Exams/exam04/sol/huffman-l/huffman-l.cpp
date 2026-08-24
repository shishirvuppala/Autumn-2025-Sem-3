#include "huffman-l.h"
#include <iostream>

struct Symbol
{
    long long freq;
    int original_index;

    bool operator<(const Symbol &other) const
    {
        return freq < other.freq;
    }
};

// The value in package stores the sum of frequencies.
struct Package
{
    long long value;
    std::vector<int> original_indices;

    bool operator<(const Package &other) const
    {
        return value < other.value;
    }
};

std::ostream &operator<<(std::ostream &os, Package const &p) {
    os << p.value;
    os << "[";
    bool b = false;
    for(int i : p.original_indices) {
      if(b) os << ",";
      b = true;
      os << i;
    }
    os << "]";
    return os;
}

std::vector<int> find_lengths(const std::vector<long long> &frequencies, int n, int L)
{

    // Sort the symbols by frequency
    std::vector<Symbol> symbols(n);
    for (int i = 0; i < n; ++i)
    {
        symbols[i] = {frequencies[i], i};
    }
    std::sort(symbols.begin(), symbols.end());

    // Create L lists, one for each denomination 2^-1 to 2^-L.
    std::vector<std::list<Package>> lists(L + 1);

    // Populate each list with the n initial "coins" (symbols).
    for (int j = 1; j <= L; ++j)
    {
        for (int i = 0; i < n; ++i)
        {
            lists[j].push_back({symbols[i].freq, {symbols[i].original_index}});
        }
    }

    // Perform the package-merge process.
    std::list<Package> packages_from_below;

    // Start from the longest length list (L) and work up
    for (int j = L; j >= 1; --j)
    {

        // Merge packages from level j+1 into level j
        lists[j].merge(packages_from_below);

        // std::cout << "----- lists[j] -------\n";
        // for(auto& p : lists[j]) std::cout << p << "\n";

        // Package items in the current list in pairs
        while (lists[j].size() >= 2)
        {
            Package p1 = lists[j].front();
            lists[j].pop_front();
            Package p2 = lists[j].front();
            lists[j].pop_front();

            // Create a new package
            Package new_package;
            new_package.value = p1.value + p2.value;

            // Combine
            new_package.original_indices = p1.original_indices;
            new_package.original_indices.insert(
                new_package.original_indices.end(),
                p2.original_indices.begin(),
                p2.original_indices.end());

            // This new package is for the next level up (j-1)
            packages_from_below.push_back(new_package);
        }

        // std::cout << "----- FROM BELOW -------\n";
        // for(auto& p : packages_from_below) std::cout << p << "\n";
    }

    std::list<Package> &final_list = packages_from_below;

    // Select the n-1 packages with the smallest value.
    final_list.sort();

    // Calculate the lengths h_i.
    std::vector<int> h(n, 0);
    int packages_selected = 0;

    for (const auto &package : final_list)
    {
        if (packages_selected >= n - 1)
        {
            break;
        }

        // Count the occurrences of each original symbol in this package
        for (int original_idx : package.original_indices)
        {
            h[original_idx]++;
        }
        packages_selected++;
    }

    return h;
}
