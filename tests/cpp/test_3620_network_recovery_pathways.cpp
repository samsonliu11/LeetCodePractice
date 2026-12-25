#include "test_util.h"

#include "../../C++/3620-network-recovery-pathways.cpp"

static int solve(vector<vector<int>> edges, vector<bool> online, long long k) {
    return Solution().findMaxPathScore(edges, online, k);
}

static void walk(const vector<vector<int>>& edges, const vector<bool>& online, int v, long long left,
                 int weakest, int& best) {
    if (v + 1 == static_cast<int>(online.size())) best = max(best, weakest);
    for (const auto& e : edges) {
        if (e[0] == v && online[e[1]] && e[2] <= left) {
            walk(edges, online, e[1], left - e[2], min(weakest, e[2]), best);
        }
    }
}

int main() {
    CHECK_EQ(solve({{0, 1, 5}, {1, 3, 10}, {0, 2, 3}, {2, 3, 4}}, {true, true, true, true}, 10LL), 3);
    CHECK_EQ(solve({{0, 1, 7}, {1, 4, 5}, {0, 2, 6}, {2, 3, 6}, {3, 4, 2}, {2, 4, 6}}, {true, true, true, false, true}, 12LL), 6);
    int reachable = 0;
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(2, 7);
        vector<int> rank(n - 1);
        iota(rank.begin(), rank.end(), 0);
        shuffle(rank.begin() + 1, rank.end(), test::rng());
        rank.push_back(n - 1);
        vector<vector<int>> edges;
        for (int a = 0; a < n; ++a) {
            for (int b = a + 1; b < n; ++b) {
                if (test::rand_int(0, 2)) edges.push_back({rank[a], rank[b], test::rand_int(0, 12)});
            }
        }
        vector<bool> online(n, true);
        for (int v = 1; v + 1 < n; ++v) online[v] = test::rand_int(0, 4) > 0;
        const int k = test::rand_int(0, 30);
        int best = -1;
        walk(edges, online, 0, k, INT_MAX, best);
        reachable += best >= 0;
        CHECK_EQ(solve(edges, online, k), best);
    }
    CHECK(reachable > 500);
    vector<vector<int>> chain;
    for (int v = 0; v + 1 < 50000; ++v) chain.push_back({v, v + 1, 1000000000});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(chain, vector<bool>(50000, true), 50000000000000LL), 1000000000);
        CHECK_EQ(solve(chain, vector<bool>(50000, true), 49998999999999LL), -1);
    }), 300);
    return test::finish("3620");
}
