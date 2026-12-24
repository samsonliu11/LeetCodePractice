#include "test_util.h"

#include "../../C++/1928-minimum-cost-to-reach-destination-in-time.cpp"

// Enumerates simple paths; revisiting a city never lowers fee or time.
static int brute(int maxTime, const vector<vector<int>>& edges, const vector<int>& fees) {
    const int n = fees.size();
    int best = INT_MAX;
    const function<void(int, int, int, int)> walk = [&](int city, int seen, int time, int cost) {
        if (time > maxTime) return;
        if (city == n - 1) best = min(best, cost);
        for (const auto& e : edges) {
            if (e[0] != city && e[1] != city) continue;
            const int next = e[0] + e[1] - city;
            if (!(seen >> next & 1)) walk(next, seen | 1 << next, time + e[2], cost + fees[next]);
        }
    };
    walk(0, 1, 0, fees[0]);
    return best == INT_MAX ? -1 : best;
}

int main() {
    const auto solve = [](int maxTime, vector<vector<int>> edges, vector<int> fees) {
        return Solution().minCost(maxTime, edges, fees);
    };
    const vector<vector<int>> edges{{0, 1, 10}, {1, 2, 10}, {2, 5, 10}, {0, 3, 1}, {3, 4, 10}, {4, 5, 15}};
    const vector<int> fees{5, 1, 2, 20, 20, 3};
    CHECK_EQ(solve(30, edges, fees), 11);
    CHECK_EQ(solve(29, edges, fees), 48);
    CHECK_EQ(solve(25, edges, fees), -1);
    CHECK_EQ(solve(1, {{0, 1, 5}, {1, 0, 1}}, {1, 1}), 2);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 6), count = test::rand_int(n - 1, 10);
        vector<vector<int>> graph;
        for (int i = 0; i < count; ++i) {
            const int u = test::rand_int(0, n - 1), v = (u + test::rand_int(1, n - 1)) % n;
            graph.push_back({u, v, test::rand_int(1, 6)});
        }
        const auto cost = test::rand_ints(n, 1, 20);
        const int limit = test::rand_int(1, 20);
        CHECK_EQ(solve(limit, graph, cost), brute(limit, graph, cost));
    }
    vector<vector<int>> chain;
    for (int i = 0; i + 1 < 1000; ++i) chain.push_back({i, i + 1, 1});
    chain.push_back({0, 999, 1000});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(1000, chain, vector<int>(1000, 1000)), 2000);
        CHECK_EQ(solve(999, chain, vector<int>(1000, 1000)), 1000000);
    }), 300);
    return test::finish("1928");
}
