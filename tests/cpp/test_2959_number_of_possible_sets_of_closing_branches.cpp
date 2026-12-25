#include "test_util.h"

#include "../../C++/2959-number-of-possible-sets-of-closing-branches.cpp"

static int solve(int n, int maxDistance, vector<vector<int>> roads) {
    return Solution().numberOfSets(n, maxDistance, roads);
}

static int brute(int n, int limit, const vector<vector<int>>& roads) {
    int total = 0;
    for (int mask = 0; mask < 1 << n; ++mask) {
        vector<vector<int>> d(n, vector<int>(n, 1000000));
        for (int v = 0; v < n; ++v) d[v][v] = 0;
        for (const auto& r : roads) {
            if (!(mask >> r[0] & 1) || !(mask >> r[1] & 1)) continue;
            d[r[0]][r[1]] = d[r[1]][r[0]] = min(d[r[0]][r[1]], r[2]);
        }
        for (int k = 0; k < n; ++k) {
            for (int a = 0; a < n; ++a) {
                for (int b = 0; b < n; ++b) d[a][b] = min(d[a][b], d[a][k] + d[k][b]);
            }
        }
        bool good = true;
        for (int a = 0; a < n; ++a) {
            for (int b = 0; b < n; ++b) {
                if ((mask >> a & 1) && (mask >> b & 1)) good = good && d[a][b] <= limit;
            }
        }
        total += good;
    }
    return total;
}

int main() {
    CHECK_EQ(solve(3, 5, {{0, 1, 2}, {1, 2, 10}, {0, 2, 10}}), 5);
    CHECK_EQ(solve(3, 5, {{0, 1, 20}, {0, 1, 10}, {1, 2, 2}, {0, 2, 2}}), 7);
    CHECK_EQ(solve(1, 10, {}), 2);
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(1, 7);
        vector<vector<int>> roads;
        for (int v = 1; v < n; ++v) roads.push_back({v, test::rand_int(0, v - 1), test::rand_int(1, 20)});
        for (int extra = test::rand_int(0, 8); n > 1 && extra > 0; --extra) {
            const int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            if (a != b) roads.push_back({a, b, test::rand_int(1, 20)});
        }
        const int limit = test::rand_int(1, 50);
        CHECK_EQ(solve(n, limit, roads), brute(n, limit, roads));
    }
    vector<vector<int>> dense;
    for (int i = 0; i < 1000; ++i) {
        const int a = i % 10;
        dense.push_back({a, (a + 1 + i / 10 % 9) % 10, test::rand_int(1, 1000)});
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(10, 100000, dense), 1024); }), 100);
    return test::finish("2959");
}
