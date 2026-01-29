#include <iostream>
#include <numeric>
#include <string>
#include <unordered_map>

using ull = unsigned long long;

struct PairHash {
    std::size_t operator()(const std::pair<char, ull>& p) const {
        const std::size_t h1 = std::hash<char>{}(p.first);
        const std::size_t h2 = std::hash<ull>{}(p.second);
        return h1 + h2;
    }
};

class Wordgame {
public:

    std::unordered_map<std::pair<char, ull>, ull, PairHash> wordgame_map{};
    ull findpos(ull target, char prec) {
        if (target == 0) return 1;
        if (const auto it = wordgame_map.find({prec, target}); it != wordgame_map.end()) {
            return it->second;
        }
        ull sum = 0;
        for (char c = 'A'; c <= 'Z'; c++) {
            if (c == prec) {
                continue;
            }
            if (target >= (c+1 - 'A')) {
                ull pos = findpos(target -(c+1-'A'), c);
                sum += pos;
            }
        }
        wordgame_map[{prec, target}] = sum;
        return sum;
    }
    ull findpos_le(ull target, char prec, const std::string& s, size_t pos) {
        ull sum = 0;
        if (pos != s.size() - 1) {
            if (target >= (s.at(pos)+1-'A')) {
                sum += findpos_le(target-(s.at(pos)+1-'A'), s.at(pos), s, pos + 1);
            }
        }
        if (target == 0) return 1;
        for (char c = 'A'; c < s.at(pos); c++) {
            if (c == prec) {
                continue;
            }
            if (target >=(c+1-'A')) {
                sum += findpos(target-(c+1-'A'), c);
            }
        }
        return sum;
    }
};
ull wordgame(const std::string& s) {
    Wordgame w{};
    ull score = std::accumulate(s.begin(), s.end(), 0ULL, [](ull sum, char c) {return sum + (c+1-'A');});
    ull ways = 0;
    ways += w.findpos_le(score, '\0', s, 0);

    return ways + 1;
}
