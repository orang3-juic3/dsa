#include "lcs.h"
#include <string>
#include <vector>

class LCS {
public:
    std::vector<std::vector<int>> table{};
    const std::string_view a;
    const std::string_view b;
    explicit LCS(const std::string& _a,const std::string& _b) : a(_a), b(_b) {
        table.insert(table.end(), a.size(), std::vector<int>(b.size(),-1));
    }
    // for a given i
    int lcs_td(int i, int j) {
        if (i >= a.size() || j >= b.size()) return 0;
        if (table[i][j] != -1) {
            return table[i][j];
        }
        if (a.at(i) == b.at(j)) {
            return save_to_table(1 + lcs_td(i + 1, j + 1), i, j);
        }
        save_to_table(std::max(0 + lcs_td(i+1, j )
                , 0 + lcs_td(i, j + 1)), i,j);
        return table[i][j];
    }
    int lcs_bu() {
        table = std::vector<std::vector<int>>(a.size() + 1, std::vector<int>(b.size() + 1, 0));
        for (size_t i{a.size()} ; i--;) {
            for (size_t j{b.size()} ; j--;) {
                if (a.at(i) == b.at(j)) {
                    table[i][j] = 1 + table[i+1][j+1];
                } else {
                    table[i][j] = std::max(table[i+1][j],table[i][j+1]);
                }
            }
        }
        return table[0][0];
    }

    int save_to_table(int val, int i, int j) {
        table[i][j] = val;
        return val;
    }
};

int lcs(const std::string& a,const std::string& b, char _i) {
    LCS lcs(a,b);
    if (_i) {
        int max = -1;
        for (int i = 0; i < a.size(); ++i) {
            max = std::max(max, lcs.lcs_td(i,0));
        }
        return max;
    }
    return lcs.lcs_bu();
}
