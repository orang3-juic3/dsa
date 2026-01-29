#include <iostream>
#include <numeric>
#include <vector>

class DoubleWeightedUnionFind {
public:

    std::vector<size_t> ids;
    std::vector<size_t> size;
    std::vector<std::vector<int>>* fish = nullptr;
    size_t row;
    size_t col;
    explicit DoubleWeightedUnionFind(const size_t row_, const size_t col_, std::vector<std::vector<int>>& grid)
    : ids(row_*col_), size(row_*col_, 1) {
        std::iota(ids.begin(), ids.end(), 0);
        fish = &grid;
        row = row_;
        col = col_;
    }
    bool find(const size_t i, const size_t j) const {
        return root(i) == root(j);
    }
    size_t _union(const size_t i, const size_t j) {
        const size_t i_r = root(i);
        const size_t j_r = root(j);
        if (i_r == j_r) return (*fish)[i_r / col][i_r % col];
        if (size[i_r] < size[j_r]) {
            ids[i_r] = ids[j_r];
            size[j_r] += size[i_r];
            (*fish)[i_r / col][i_r % col] += (*fish)[j_r / col][j_r % col];
            return (*fish)[j_r / col][j_r % col];
        }
        ids[j_r] = ids[i_r];
        size[i_r] += size[j_r];
        (*fish)[j_r / col][j_r % col] += (*fish)[i_r / col][i_r % col];
        return (*fish)[i_r / col][i_r % col];
    }
private:
    size_t root(size_t i) const {
        while (i != ids[i]) {
            i = root(ids[i]);
        }
        return i;
    }
};


class Solution2658 {
public:
    int findMaxFish(std::vector<std::vector<int>>& grid) {
        const size_t row = grid.size();
        const size_t col = grid[0].size();
        const size_t n = row * col;
        size_t size_max = 0;
        DoubleWeightedUnionFind w(row,col,grid);
        for (size_t i{0} ; i < n; ++i) {
            const int y = i / col;
            const int x = i % col;
            if (!checkV(y,x,row,col,grid)) continue;
            if (checkV(y, x+1, row, col,grid)) {
                size_max = std::max(size_max, w._union(conv(y, x+1, grid), i));
            }
            if (checkV(y-1, x, row, col,grid)) {
                size_max = std::max(size_max, w._union(conv(y-1, x, grid), i));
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