#include <iostream>
#include <numeric>
#include <vector>
#include "fish2658.cpp"
#include "wordgame.h"
#include "lcs.h"

class WeightedUnionFind {
public:

    std::vector<size_t> ids;
    std::vector<size_t> size;
    explicit WeightedUnionFind(const size_t n) : ids(n), size(n, 1) {
        std::iota(ids.begin(), ids.end(), 0);
    }
    bool find(const size_t i, const size_t j) const {
        return root(i) == root(j);
    }
    size_t _union(const size_t i, const size_t j) {
        const size_t i_r = root(i);
        const size_t j_r = root(j);
        if (i_r == j_r) return size[i_r];
        if (size[i_r] < size[j_r]) {
            ids[i_r] = ids[j_r];
            size[j_r] += size[i_r];
            return size[j_r];
        }
        ids[j_r] = ids[i_r];
        size[i_r] += size[j_r];
        return size[i_r];
    }
private:
    size_t root(size_t i) const {
        while (i != ids[i]) {
            i = ids[ids[i]];
            i = ids[i];
        }
        return i;
    }
};


class Solution {
public:
    int maxAreaOfIsland(std::vector<std::vector<int>>& grid) {
        const size_t row = grid.size();
        const size_t col = grid[0].size();
        const size_t n = row * col;
        size_t size_max = 0;
        WeightedUnionFind w(n);
        for (size_t i{0} ; i < n; ++i) {
            const int y = i / col;
            const int x = i % col;
            if (!checkV(y,x,row,col,grid)) continue;
            if (checkV(y, x+1, row, col,grid)) {
                size_max = std::max(size_max, w._union(conv(y, x+1, grid), i));
            }
            if (checkV(y+1, x, row, col,grid)) {
                size_max = std::max(size_max, w._union(conv(y+1, x, grid), i));
            }
            if (checkV(y-1, x, row, col,grid)) {
                size_max = std::max(size_max, w._union(conv(y-1, x, grid), i));
            }
            if (checkV(y, x-1, row, col,grid)) {
                size_max = std::max(size_max, w._union(conv(y, x-1, grid), i));
            }
            if (size_max < 1) size_max = 1;
        }
        return size_max;
    }
    static size_t conv(int y, int x, std::vector<std::vector<int>>& grid) {
        const size_t row = grid[0].size();
        return y * row + x;
    }
    static bool checkV(int y, int x, size_t n, size_t m,std::vector<std::vector<int>>& grid) {
        if (x < 0 || y < 0) return false;
        if ( y < n && x < m) {
            return  grid[static_cast<size_t>(y)][static_cast<size_t>(x)];
        }
        return false;
    }
};
void insertion_sort(std::vector<int> &v) {
    if (v.empty() || v.size() == 1) return;
    for (size_t i = 1; i < v.size(); ++i) {
        int key = v[i];
        for (int j = i-1; j>=0 && v[j] > key; --j) {
            v[j+1] = v[j];
            v[j] = key;
        }
    }
}
int main() {
    /*std::vector<std::vector<int>> grid =

        {{0,0,1,0,0,0,0,1,0,0,0,0,0}
        ,{0,0,0,0,0,0,0,1,1,1,0,0,0}
        ,{0,1,1,0,1,0,0,0,0,0,0,0,0}
        ,{0,1,0,0,1,1,0,0,1,0,1,0,0}
        ,{0,1,0,0,1,1,0,0,1,1,1,0,0}
        ,{0,0,0,0,0,0,0,0,0,0,1,0,0}
        ,{0,0,0,0,0,0,0,1,1,1,0,0,0}
        ,{0,0,0,0,0,0,0,1,1,0,0,0,0}
    };
    Solution s;
    std::cout <<  s.maxAreaOfIsland(grid);*/
    std::string s;
    std::string s2;
    std::cin >> s;
    std::cin >> s2;
    std::cout << lcs(s,s2, 0) << std::endl;
    std::cout << lcs(s,s2, 1) << std::endl;


}