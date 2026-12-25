#include "test_util.h"

#include "../../C++/2846-minimum-edge-weight-equilibrium-queries-in-a-tree.cpp"

static vector<int> brute(int n, const vector<vector<int>>& edges, const vector<vector<int>>& queries) {
    vector<int> answer;
    for (const auto& query : queries) {
        // Remember the weights on the way to each node by relaxing the edges repeatedly.
        vector<string> path(n, "?");
        path[query[0]].clear();
        for (int round = 0; round < n; ++round) {
            for (const auto& e : edges) {
                if (path[e[0]] != "?" && path[e[1]] == "?") path[e[1]] = path[e[0]] + static_cast<char>(e[2]);
                if (path[e[1]] != "?" && path[e[0]] == "?") path[e[0]] = path[e[1]] + static_cast<char>(e[2]);
            }
        }
        const string& way = path[query[1]];
        int fewest = static_cast<int>(way.size());
        for (int w = 1; w <= 26; ++w) {
            fewest = min(fewest, static_cast<int>(way.size() - count(way.begin(), way.end(), static_cast<char>(w))));
        }
        answer.push_back(fewest);
    }
    return answer;
}

static vector<vector<int>> random_tree(int n, int reach, int heaviest) {
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin(), name.end(), test::rng());
    vector<vector<int>> edges;
    for (int v = 1; v < n; ++v) {
        edges.push_back({name[v], name[test::rand_int(max(0, v - reach), v - 1)], test::rand_int(1, heaviest)});
    }
    return edges;
}

static vector<vector<int>> random_queries(int n, int m) {
    vector<vector<int>> queries(m);
    for (auto& query : queries) query = test::rand_ints(2, 0, n - 1);
    return queries;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> edges, vector<vector<int>> queries) {
        return Solution().minOperationsQueries(n, edges, queries);
    };
    CHECK_EQ(solve(7, {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {3, 4, 2}, {4, 5, 2}, {5, 6, 2}}, {{0, 3}, {3, 6}, {2, 6}, {0, 6}}),
             (vector<int>{0, 0, 1, 3}));
    CHECK_EQ(solve(8, {{1, 2, 6}, {1, 3, 4}, {2, 4, 6}, {2, 5, 3}, {3, 6, 6}, {3, 0, 8}, {7, 0, 2}}, {{4, 6}, {0, 4}, {6, 5}, {7, 4}}),
             (vector<int>{1, 2, 2, 3}));
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 12);
        const auto edges = random_tree(n, test::rand_int(1, 12), test::rand_int(1, 26));
        const auto queries = random_queries(n, 6);
        CHECK_EQ(solve(n, edges, queries), brute(n, edges, queries));
    }
    const auto edges = random_tree(10000, 1, 26);
    const auto queries = random_queries(10000, 20000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(10000, edges, queries).size(), size_t{20000}); }), 300);
    return test::finish("2846");
}
