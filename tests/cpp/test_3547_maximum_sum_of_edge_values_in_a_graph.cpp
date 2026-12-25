#include "test_util.h"

#include "../../C++/3547-maximum-sum-of-edge-values-in-a-graph.cpp"

static long long solve(int n, vector<vector<int>> edges) {
    return Solution().maxScore(n, edges);
}

int main() {
    CHECK_EQ(solve(4, {{0, 1}, {1, 2}, {2, 3}}), 23LL);
    CHECK_EQ(solve(6, {{0, 3}, {4, 5}, {2, 0}, {1, 3}, {2, 4}, {1, 5}}), 82LL);
    for (int n = 2; n <= 8; ++n) {
        for (const bool cycle : {false, true}) {
            if (cycle && n == 2) continue;
            vector<vector<int>> edges;
            for (int i = 1; i < n; ++i) edges.push_back({i - 1, i});
            if (cycle) edges.push_back({n - 1, 0});
            vector<int> label(n);
            iota(label.begin(), label.end(), 1);
            long long best = 0;
            do {
                long long score = 0;
                for (const auto& e : edges) score += label[e[0]] * label[e[1]];
                best = max(best, score);
            } while (next_permutation(label.begin(), label.end()));
            CHECK_EQ(solve(n, edges), best);
        }
    }
    CHECK_EQ(solve(50000, vector<vector<int>>(49999, {0, 1})), 41667916575001LL);
    return test::finish("3547");
}
