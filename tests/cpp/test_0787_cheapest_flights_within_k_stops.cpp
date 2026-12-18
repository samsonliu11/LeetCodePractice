#include "test_util.h"
#include "../../C++/0787-cheapest-flights-within-k-stops.cpp"

static int best;

static void dfs(const vector<vector<int>>& f, int u, int dst, int edges_left, int cost) {
    if (u == dst) best = best < 0 ? cost : min(best, cost);
    if (edges_left == 0) return;
    for (const auto& e : f)
        if (e[0] == u) dfs(f, e[1], dst, edges_left - 1, cost + e[2]);
}

static int brute(const vector<vector<int>>& f, int src, int dst, int k) {
    best = -1;
    dfs(f, src, dst, k + 1, 0);
    return best;
}

int main() {
    {
        vector<vector<int>> f = {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}};
        CHECK_EQ(Solution().findCheapestPrice(4, f, 0, 3, 1), 700);
    }
    {
        vector<vector<int>> f = {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}};
        CHECK_EQ(Solution().findCheapestPrice(3, f, 0, 2, 1), 200);
        CHECK_EQ(Solution().findCheapestPrice(3, f, 0, 2, 0), 500);
    }
    {
        vector<vector<int>> f = {{0, 1, 5}};
        CHECK_EQ(Solution().findCheapestPrice(3, f, 0, 2, 2), -1);
    }

    for (int iter = 0; iter < 2000; ++iter) {
        const int n = test::rand_int(2, 5);
        vector<vector<int>> f;
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v)
                if (u != v && test::rand_int(0, 2) == 0) f.push_back({u, v, test::rand_int(1, 20)});
        int src = test::rand_int(0, n - 1), dst = test::rand_int(0, n - 1);
        while (dst == src) dst = test::rand_int(0, n - 1);
        const int k = test::rand_int(0, n - 1);
        CHECK_EQ(Solution().findCheapestPrice(n, f, src, dst, k), brute(f, src, dst, k));
    }

    const int n = 100;
    vector<vector<int>> f;
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v) f.push_back({u, v, v - u == 1 ? 1 : 10000});
    int out = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 20; ++rep) out = Solution().findCheapestPrice(n, f, 0, n - 1, n - 1);
    });
    CHECK_EQ(out, n - 1);
    CHECK_FAST(ms, 1000.0);
    return test::finish("0787");
}
