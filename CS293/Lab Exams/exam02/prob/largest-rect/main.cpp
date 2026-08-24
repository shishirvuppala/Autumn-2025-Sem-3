#include "common.h"
#include "largest-rect.h"

int main(int argc, char** argv){
    if (argc > 1) {
        if (freopen(argv[1], "r", stdin) == nullptr) // cin redirects to file argv[1]
        {
            std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
            return 1;
        }
    }
    std::vector<int> heights;
    int height;
    while (std::cin >> height) {
        heights.push_back(height);
    }

    long long result = largestRectangleArea(heights);
    std::cout << result << std::endl;

    return 0;
}
