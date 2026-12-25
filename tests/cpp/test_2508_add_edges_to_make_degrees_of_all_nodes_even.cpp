#include "test_util.h"

#include "../../C++/2508-add-edges-to-make-degrees-of-all-nodes-even.cpp"

static bool solve(int n, vector<vector<int>> edges) {
    return Solution().isPossible(n, edges);
}

static bool brute(int n, const vector<vector<int>>& edges) {
    vector<int> degree(n + 1);
    set<pair<int, int>> used;
    for (const auto& e : edges) {
        ++degree[e[0]];
        ++degree[e[1]];
        used.insert(minmax(e[0], e[1]));
    }
    vector<pair<int, int>> fresh{{0, 0}};
    for (int a = 1; a <= n; ++a) {
        for (int b = a + 1; b <= n; ++b) {
            if (!used.count({a, b})) fresh.emplace_back(a, b);
        }
    }
    for (size_t i = 0; i < fresh.size(); ++i) {
        for (size_t j = i ? i + 1 : 0; j < fresh.size(); ++j) {
            auto d = degree;
            for (const auto& [a, b] : {fresh[i], fresh[j]}) ++d[a], ++d[b];
            if (all_of(d.begin() + 1, d.end(), [](int x) { return x % 2 == 0; })) return true;
        }
    }
    return false;
}

int main() {
    CHECK_EQ(solve(5, {{1, 2}, {2, 3}, {3, 4}, {4, 2}, {1, 4}, {2, 5}}), true);
    CHECK_EQ(solve(4, {{1, 2}, {3, 4}}), true);
    CHECK_EQ(solve(4, {{1, 2}, {1, 3}, {1, 4}}), false);
    for (int round = 0; round < 2500; ++round) {
        const int n = test::rand_int(3, 7), density = test::rand_int(20, 95);
        vector<vector<int>> edges;
        for (int a = 1; a <= n; ++a) {
            for (int b = a + 1; b <= n; ++b) {
                if (test::rand_int(1, 100) <= density) edges.push_back({a, b});
            }
        }
        if (edges.size() >= 2) CHECK_EQ(solve(n, edges), brute(n, edges));
    }
    vector<vector<int>> path;
    for (int i = 1; i < 100000; ++i) path.push_back({i, i + 1});
    CHECK_EQ(solve(100000, path), true);
    return test::finish("2508");
}
