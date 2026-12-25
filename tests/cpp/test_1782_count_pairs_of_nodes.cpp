#include "test_util.h"

#include "../../C++/1782-count-pairs-of-nodes.cpp"

static vector<int> solve(int n, vector<vector<int>> edges, vector<int> queries) {
    return Solution().countPairs(n, edges, queries);
}

int main() {
    CHECK_EQ(solve(4, {{1, 2}, {2, 4}, {1, 3}, {2, 3}, {2, 1}}, {2, 3}), (vector<int>{6, 5}));
    CHECK_EQ(solve(5, {{1, 5}, {1, 5}, {3, 4}, {2, 5}, {1, 3}, {5, 1}, {2, 3}, {2, 5}}, {1, 2, 3, 4, 5}), (vector<int>{10, 10, 9, 8, 6}));
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(2, 8), m = test::rand_int(1, 20);
        vector<vector<int>> edges;
        while (static_cast<int>(edges.size()) < m) {
            const int a = test::rand_int(1, n), b = test::rand_int(1, n);
            if (a != b) edges.push_back({a, b});
        }
        const auto queries = test::rand_ints(5, 0, m - 1);
        vector<int> expected;
        for (int query : queries) {
            int count = 0;
            for (int a = 1; a <= n; ++a) {
                for (int b = a + 1; b <= n; ++b) {
                    count += query < count_if(edges.begin(), edges.end(), [&](const vector<int>& e) {
                        return e[0] == a || e[0] == b || e[1] == a || e[1] == b;
                    });
                }
            }
            expected.push_back(count);
        }
        CHECK_EQ(solve(n, edges, queries), expected);
    }
    vector<vector<int>> edges;
    for (int i = 0; i < 100000; ++i) {
        const int a = test::rand_int(1, 20000);
        edges.push_back({a, a % 20000 + 1});
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(20000, edges, vector<int>(20, 0))[0] > 100000000, true);
    }), 500);
    return test::finish("1782");
}
