#include "test_util.h"

#include "../../C++/3108-minimum-cost-walk-in-weighted-graph.cpp"

static vector<int> solve(int n, vector<vector<int>> edges, vector<vector<int>> query) {
    return Solution().minimumCost(n, edges, query);
}

int main() {
    CHECK_EQ(solve(5, {{0, 1, 7}, {1, 3, 7}, {1, 2, 1}}, {{0, 3}, {3, 4}}), (vector<int>{1, -1}));
    CHECK_EQ(solve(3, {{0, 2, 7}, {0, 1, 15}, {1, 2, 6}, {1, 2, 1}}, {{1, 2}}), (vector<int>{0}));
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(2, 6);
        vector<vector<int>> edges, queries;
        for (int i = test::rand_int(0, 7); i > 0; --i) {
            const int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            if (a != b) edges.push_back({a, b, test::rand_int(0, 31) | test::rand_int(0, 31)});
        }
        vector<int> expected;
        for (int s = 0; s < n; ++s) {
            set<pair<int, int>> seen{{s, 31}};
            vector<pair<int, int>> stack{{s, 31}};
            while (!stack.empty()) {
                const auto [v, mask] = stack.back();
                stack.pop_back();
                for (const auto& e : edges) {
                    if (e[0] != v && e[1] != v) continue;
                    const pair<int, int> next{e[0] ^ e[1] ^ v, mask & e[2]};
                    if (seen.insert(next).second) stack.push_back(next);
                }
            }
            for (int t = 0; t < n; ++t) {
                if (s == t) continue;
                int best = -1;
                for (const auto& [v, mask] : seen) {
                    if (v == t && (best < 0 || mask < best)) best = mask;
                }
                queries.push_back({s, t});
                expected.push_back(best);
            }
        }
        CHECK_EQ(solve(n, edges, queries), expected);
    }
    vector<vector<int>> path;
    for (int i = 0; i + 1 < 100000; ++i) path.push_back({i, i + 1, 65535});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(100000, path, {{0, 99999}}), vector<int>{65535});
    }), 100);
    return test::finish("3108");
}
