#include "test_util.h"

#include "../../C++/1349-maximum-students-taking-exam.cpp"

static int brute(const vector<vector<char>>& seats) {
    vector<pair<int, int>> good;
    for (size_t r = 0; r < seats.size(); ++r) {
        for (size_t c = 0; c < seats[0].size(); ++c) {
            if (seats[r][c] == '.') good.push_back({static_cast<int>(r), static_cast<int>(c)});
        }
    }
    int best = 0;
    for (int mask = 0; mask < 1 << good.size(); ++mask) {
        bool honest = true;
        for (size_t i = 0; i < good.size(); ++i) {
            for (size_t j = i + 1; j < good.size(); ++j) {
                if (!(mask >> i & 1) || !(mask >> j & 1)) continue;
                const int dr = abs(good[i].first - good[j].first);
                honest = honest && !(dr <= 1 && abs(good[i].second - good[j].second) == 1);
            }
        }
        if (honest) best = max(best, static_cast<int>(bitset<16>(mask).count()));
    }
    return best;
}

int main() {
    const auto solve = [](vector<vector<char>> seats) { return Solution().maxStudents(seats); };
    CHECK_EQ(solve({{'#', '.', '#', '#', '.', '#'}, {'.', '#', '#', '#', '#', '.'}, {'#', '.', '#', '#', '.', '#'}}),
             4);
    CHECK_EQ(solve({{'.', '#'}, {'#', '#'}, {'#', '.'}, {'#', '#'}, {'.', '#'}}), 3);
    CHECK_EQ(solve({{'#', '.', '.', '.', '#'}, {'.', '#', '.', '#', '.'}, {'.', '.', '#', '.', '.'}, {'.', '#', '.', '#', '.'}, {'#', '.', '.', '.', '#'}}),
             10);
    for (int round = 0; round < 250; ++round) {
        const int m = test::rand_int(1, 4), n = test::rand_int(1, 12 / m);
        vector<vector<char>> seats(m, vector<char>(n));
        for (auto& row : seats) {
            for (char& seat : row) seat = test::rand_int(0, 2) ? '.' : '#';
        }
        CHECK_EQ(solve(seats), brute(seats));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<vector<char>>(8, vector<char>(8, '.'))), 32);
    }), 50);
    return test::finish("1349");
}
