#include "test_util.h"

#include "../../C++/2509-cycle-length-queries-in-a-tree.cpp"

static vector<int> solve(int n, vector<vector<int>> queries) {
    return Solution().cycleLengthQueries(n, queries);
}

int main() {
    CHECK_EQ(solve(3, {{5, 3}, {4, 7}, {2, 3}}), (vector<int>{4, 5, 3}));
    CHECK_EQ(solve(2, {{1, 2}}), (vector<int>{2}));
    const int nodes = 63;
    vector<vector<int>> distance(nodes + 1, vector<int>(nodes + 1, 1000)), queries;
    for (int v = 1; v <= nodes; ++v) {
        distance[v][v] = 0;
        if (v > 1) distance[v][v / 2] = distance[v / 2][v] = 1;
    }
    for (int k = 1; k <= nodes; ++k) {
        for (int a = 1; a <= nodes; ++a) {
            for (int b = 1; b <= nodes; ++b) distance[a][b] = min(distance[a][b], distance[a][k] + distance[k][b]);
        }
    }
    vector<int> expected;
    for (int a = 1; a <= nodes; ++a) {
        for (int b = 1; b <= nodes; ++b) {
            if (a == b) continue;
            queries.push_back({a, b});
            expected.push_back(distance[a][b] + 1);
        }
    }
    CHECK_EQ(solve(6, queries), expected);
    CHECK_EQ(solve(30, {{1 << 29, (1 << 30) - 1}}), vector<int>{59});
    return test::finish("2509");
}
