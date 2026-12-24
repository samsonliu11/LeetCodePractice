#include "test_util.h"

#include "../../C++/2421-number-of-good-paths.cpp"

static int brute(const vector<int>& vals, const vector<vector<int>>& edges) {
    const int n = vals.size();
    vector<vector<int>> graph(n);
    for (const auto& e : edges) {
        graph[e[0]].push_back(e[1]);
        graph[e[1]].push_back(e[0]);
    }
    int paths = 0;
    for (int start = 0; start < n; ++start) {
        const function<void(int, int)> walk = [&](int node, int parent) {
            if (vals[node] > vals[start]) return;
            paths += vals[node] == vals[start] && node >= start;
            for (int next : graph[node])
                if (next != parent) walk(next, node);
        };
        walk(start, -1);
    }
    return paths;
}

int main() {
    const auto solve = [](vector<int> vals, vector<vector<int>> edges) {
        return Solution().numberOfGoodPaths(vals, edges);
    };
    CHECK_EQ(solve({1, 3, 2, 1, 3}, {{0, 1}, {0, 2}, {2, 3}, {2, 4}}), 6);
    CHECK_EQ(solve({1, 1, 2, 2, 3}, {{0, 1}, {1, 2}, {2, 3}, {2, 4}}), 7);
    CHECK_EQ(solve({1}, {}), 1);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 15);
        vector<vector<int>> edges;
        for (int i = 1; i < n; ++i) edges.push_back({i, test::rand_int(round % 2 ? 0 : i - 1, i - 1)});
        const auto vals = test::rand_ints(n, 0, test::rand_int(0, 6));
        CHECK_EQ(solve(vals, edges), brute(vals, edges));
    }
    vector<vector<int>> chain;
    for (int i = 1; i < 30000; ++i) chain.push_back({i, i - 1});
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<int>(30000, 100000), chain), 450015000); }), 100);
    return test::finish("2421");
}
