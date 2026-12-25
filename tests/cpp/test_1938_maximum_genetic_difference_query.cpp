#include "test_util.h"

#include "../../C++/1938-maximum-genetic-difference-query.cpp"

static vector<int> solve(vector<int> parents, vector<vector<int>> queries) {
    return Solution().maxGeneticDifference(parents, queries);
}

int main() {
    CHECK_EQ(solve({-1, 0, 1, 1}, {{0, 2}, {3, 2}, {2, 5}}), (vector<int>{2, 3, 7}));
    CHECK_EQ(solve({3, 7, -1, 2, 0, 7, 0, 2}, {{4, 6}, {1, 15}, {0, 5}}), (vector<int>{6, 14, 7}));
    for (int round = 0; round < 300; ++round) {
        const int n = test::rand_int(2, 30);
        vector<int> label(n), parents(n);
        iota(label.begin(), label.end(), 0);
        shuffle(label.begin(), label.end(), test::rng());
        parents[label[0]] = -1;
        for (int i = 1; i < n; ++i) parents[label[i]] = label[test::rand_int(max(0, i - 4), i - 1)];
        vector<vector<int>> queries;
        vector<int> expected;
        for (int i = 0; i < 10; ++i) {
            const int v = test::rand_int(0, n - 1), value = test::rand_int(0, round % 2 ? 40 : 200000);
            queries.push_back({v, value});
            int best = 0;
            for (int u = v; u >= 0; u = parents[u]) best = max(best, u ^ value);
            expected.push_back(best);
        }
        CHECK_EQ(solve(parents, queries), expected);
    }
    return test::finish("1938");
}
