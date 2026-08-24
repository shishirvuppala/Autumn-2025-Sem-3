#include "largest-rect.h"

// Students should implement their solution in this function
long long largestRectangleArea(const std::vector<int>& heights) {
    
    std::stack<int> s;
    long long maxArea = 0;
    int n = heights.size();

    for (int i = 0; i <= n; ++i) {
        int currentHeight = (i == n) ? 0 : heights[i];

        while (!s.empty() && heights[s.top()] > currentHeight) {
            int topIndex = s.top();
            s.pop();
            long long height = heights[topIndex];
            long long width = s.empty() ? i : i - s.top() - 1;
            maxArea = std::max(maxArea, height * width);
        }
        
        s.push(i);
    }

    return maxArea;
}