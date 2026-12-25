#include "test_util.h"

#include "../../C++/2603-collect-coins-in-a-tree.cpp"

static int brute(const vector<int>& coins, const vector<vector<int>>& edges) {
    const int n = static_cast<int>(coins.size());
    vector<vector<int>> dist(n, vector<int>(n, 100));
    for (int v = 0; v < n; ++v) dist[v][v] = 0;
    for (const auto& e : edges) dist[e[0]][e[1]] = dist[e[1]][e[0]] = 1;
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        }
    }
    // A closed walk over a connected set of nodes crosses each of its edges twice.
    int best = INT_MAX;
    for (int mask = 1; mask < 1 << n; ++mask) {
        int inside = 0;
        for (const auto& e : edges) inside += mask >> e[0] & mask >> e[1] & 1;
        if (inside != __builtin_popcount(mask) - 1) continue;
        bool all = true;
        for (int coin = 0; coin < n; ++coin) {
            bool near = !coins[coin];
            for (int v = 0; v < n; ++v) near = near || (mask >> v & 1 && dist[v][coin] <= 2);
            all = all && near;
        }
        if (all) best = min(best, 2 * inside);
    }
    return best;
}

static vector<vector<int>> random_tree(int n, int reach) {
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin(), name.end(), test::rng());
    vector<vector<int>> edges;
    for (int v = 1; v < n; ++v) edges.push_back({name[v], name[test::rand_int(max(0, v - reach), v - 1)]});
    return edges;
}

int main() {
    const auto solve = [](vector<int> coins, vector<vector<int>> edges) {
        return Solution().collectTheCoins(coins, edges);
    };
    CHECK_EQ(solve({1, 0, 0, 0, 0, 1}, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}}), 2);
    CHECK_EQ(solve({0, 0, 0, 1, 1, 0, 0, 1}, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {5, 6}, {5, 7}}),
             2);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 9);
        const auto edges = random_tree(n, test::rand_int(1, 4));
        const auto coins = test::rand_ints(n, 0, 1);
        CHECK_EQ(solve(coins, edges), brute(coins, edges));
    }
    const int n = 30000;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(n, 1), random_tree(n, 1)), 2 * (n - 5));
        CHECK_EQ(solve(vector<int>(n, 0), random_tree(n, 5)), 0);
    }), 200);
    return test::finish("2603");
}
