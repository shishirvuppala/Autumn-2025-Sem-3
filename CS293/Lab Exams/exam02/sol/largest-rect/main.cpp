#include "common.h"
#include "largest-rect.h"

int main() {
    std::vector<int> heights;
    int height;
    while (std::cin >> height) {
        heights.push_back(height);
    }

    long long result = largestRectangleArea(heights);
    std::cout << result << std::endl;

    return 0;
}