#include "test_util.h"

#include "../../C++/3244-shortest-distance-after-road-addition-queries-ii.cpp"

static vector<int> solve(int n, vector<vector<int>> queries) {
    return Solution().shortestDistanceAfterQueries(n, queries);
}

int main() {
    CHECK_EQ(solve(5, {{2, 4}, {0, 2}, {0, 4}}), (vector<int>{3, 2, 1}));
    CHECK_EQ(solve(4, {{0, 3}, {0, 2}}), (vector<int>{1, 1}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(3, 12);
        vector<vector<int>> queries;
        for (int attempt = 0; attempt < 25; ++attempt) {
            const int u = test::rand_int(0, n - 3), v = test::rand_int(u + 2, n - 1);
            const bool legal = none_of(queries.begin(), queries.end(), [&](const vector<int>& q) {
                return (q[0] == u && q[1] == v) || (q[0] < u && u < q[1] && q[1] < v) ||
                       (u < q[0] && q[0] < v && v < q[1]);
            });
            if (legal) queries.push_back({u, v});
        }
        vector<int> expected;
        for (size_t k = 1; k <= queries.size(); ++k) {
            vector<int> best(n);
            for (int v = 1; v < n; ++v) {
                best[v] = best[v - 1] + 1;
                for (size_t i = 0; i < k; ++i) {
                    if (queries[i][1] == v) best[v] = min(best[v], best[queries[i][0]] + 1);
                }
            }
            expected.push_back(best[n - 1]);
        }
        CHECK_EQ(solve(n, queries), expected);
    }
    vector<vector<int>> nested;
    for (int v = 2; v < 100000; ++v) nested.push_back({0, v});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(100000, nested).back() == 1); }), 100);
    return test::finish("3244");
}
