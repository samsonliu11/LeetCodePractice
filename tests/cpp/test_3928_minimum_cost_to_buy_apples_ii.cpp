#include "test_util.h"

#include "../../C++/3928-minimum-cost-to-buy-apples-ii.cpp"

static vector<int> solve(int n, vector<int> prices, vector<vector<int>> roads) {
    return Solution().minCost(n, prices, roads);
}

int main() {
    CHECK_EQ(solve(2, {8, 3}, {{0, 1, 1, 2}}), (vector<int>{6, 3}));
    CHECK_EQ(solve(3, {9, 4, 6}, {{0, 1, 1, 3}, {1, 2, 4, 2}}), (vector<int>{8, 4, 6}));
    CHECK_EQ(solve(3, {10, 11, 1}, {{0, 2, 1, 3}, {1, 2, 3, 4}, {0, 1, 5, 2}}), (vector<int>{5, 11, 1}));
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 7);
        const auto prices = test::rand_ints(n, 1, 60);
        vector<vector<int>> roads;
        vector<vector<long long>> go(n, vector<long long>(n, 1000000)), back = go;
        for (int a = 0; a < n; ++a) {
            go[a][a] = back[a][a] = 0;
            for (int b = 0; b < a; ++b) {
                if (test::rand_int(0, 1)) continue;
                const int cost = test::rand_int(1, 10), tax = test::rand_int(1, 4);
                roads.push_back({a, b, cost, tax});
                go[a][b] = go[b][a] = cost;
                back[a][b] = back[b][a] = cost * tax;
            }
        }
        for (int k = 0; k < n; ++k) {
            for (int a = 0; a < n; ++a) {
                for (int b = 0; b < n; ++b) {
                    go[a][b] = min(go[a][b], go[a][k] + go[k][b]);
                    back[a][b] = min(back[a][b], back[a][k] + back[k][b]);
                }
            }
        }
        vector<int> expected;
        for (int i = 0; i < n; ++i) {
            long long best = LLONG_MAX;
            for (int j = 0; j < n; ++j) best = min(best, go[i][j] + prices[j] + back[j][i]);
            expected.push_back(static_cast<int>(best));
        }
        CHECK_EQ(solve(n, prices, roads), expected);
    }
    vector<vector<int>> roads;
    for (int i = 0; i < 1000; ++i) {
        roads.push_back({i, (i + 1) % 1000, 1, 1});
        roads.push_back({i, (i + 37) % 1000, test::rand_int(1, 50), 2});
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(1000, vector<int>(1000, 1000000000), roads)[0] == 1000000000);
    }), 2500);
    return test::finish("3928");
}
