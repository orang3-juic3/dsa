#include <vector>
#include <algorithm>
#include "knearestpoints.h"

struct Greater {
    constexpr bool operator()(const std::vector<int>& lhs, const std::vector<int>& rhs) const
    {
        return sqrt(lhs[0] * lhs[0] + lhs[1] * lhs[1]) > sqrt(rhs[0] * rhs[0] + rhs[1] * rhs[1]);
    }
};
class Solution {
public:
    std::vector<std::vector<int>> kClosest(std::vector<std::vector<int>>& points, int k) {
        std::make_heap(points.begin(), points.end(), Greater{});
        std::vector<std::vector<int>> v{};
        v.reserve(k);
        for (int i = 0; i < k; ++i) {
            std::pop_heap(points.begin(), points.end(), Greater{});
            v.push_back(points.back());
            points.pop_back();
        }
        return v;
    }
};
