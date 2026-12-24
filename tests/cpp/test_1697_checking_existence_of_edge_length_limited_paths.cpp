#include "test_util.h"

#include "../../C++/1697-checking-existence-of-edge-length-limited-paths.cpp"

static vector<bool> brute(int n, const vector<vector<int>>& edges, const vector<vector<int>>& queries) {
    // Minimax distance between every pair through Floyd-Warshall.
    vector<vector<int>> widest(n, vector<int>(n, INT_MAX));
    for (const auto& e : edges) {
        widest[e[0]][e[1]] = min(widest[e[0]][e[1]], e[2]);
        widest[e[1]][e[0]] = min(widest[e[1]][e[0]], e[2]);
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) widest[i][j] = min(widest[i][j], max(widest[i][k], widest[k][j]));
    vector<bool> answer;
    for (const auto& q : queries) answer.push_back(widest[q[0]][q[1]] < q[2]);
    return answer;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> edges, vector<vector<int>> queries) {
        return Solution().distanceLimitedPathsExist(n, edges, queries);
    };
    CHECK(solve(3, {{0, 1, 2}, {1, 2, 4}, {2, 0, 8}, {1, 0, 16}}, {{0, 1, 2}, {0, 2, 5}}) == (vector<bool>{false, true}));
    CHECK(solve(5, {{0, 1, 10}, {1, 2, 5}, {2, 3, 9}, {3, 4, 13}}, {{0, 4, 14}, {1, 4, 13}}) == (vector<bool>{true, false}));
    const auto triples = [](int count, int n, int limit) {
        vector<vector<int>> list(count);
        for (auto& t : list) {
            const int a = test::rand_int(0, n - 1);
            t = {a, (a + test::rand_int(1, n - 1)) % n, test::rand_int(1, limit)};
        }
        return list;
    };
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 8), limit = test::rand_int(1, 10);
        const auto edges = triples(test::rand_int(1, 12), n, limit), queries = triples(test::rand_int(1, 12), n, limit + 1);
        CHECK(solve(n, edges, queries) == brute(n, edges, queries));
    }
    const auto edges = triples(100000, 100000, 1000000000), queries = triples(100000, 100000, 1000000000);
    CHECK_FAST(test::elapsed_ms([&] { solve(100000, edges, queries); }), 500);
    return test::finish("1697");
}
