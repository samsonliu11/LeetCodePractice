#include "test_util.h"
#include "../../C++/3928-minimum-cost-to-buy-apples-ii.cpp"

// Floyd-Warshall for both cost kinds, then try every shop.
static vector<int> brute(int n, const vector<int>& prices, const vector<vector<int>>& roads) {
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> a(n, vector<long long>(n, INF)), b = a;
    for (int i = 0; i < n; ++i) a[i][i] = b[i][i] = 0;
    for (const auto& r : roads) {
        a[r[0]][r[1]] = a[r[1]][r[0]] = r[2];
        b[r[0]][r[1]] = b[r[1]][r[0]] = 1LL * r[2] * r[3];
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                a[i][j] = min(a[i][j], a[i][k] + a[k][j]);
                b[i][j] = min(b[i][j], b[i][k] + b[k][j]);
            }
    vector<int> ans(n);
    for (int i = 0; i < n; ++i) {
        long long best = prices[i];
        for (int j = 0; j < n; ++j)
            if (a[i][j] < INF && b[j][i] < INF) best = min(best, a[i][j] + b[j][i] + prices[j]);
        ans[i] = best;
    }
    return ans;
}

int main() {
    {
        vector<int> p = {8, 3};
        vector<vector<int>> r = {{0, 1, 1, 2}};
        CHECK_EQ(Solution().minCost(2, p, r), (vector<int>{6, 3}));
    }
    {
        vector<int> p = {9, 4, 6};
        vector<vector<int>> r = {{0, 1, 1, 3}, {1, 2, 4, 2}};
        CHECK_EQ(Solution().minCost(3, p, r), (vector<int>{8, 4, 6}));
    }
    {
        vector<int> p = {10, 11, 1};
        vector<vector<int>> r = {{0, 2, 1, 3}, {1, 2, 3, 4}, {0, 1, 5, 2}};
        CHECK_EQ(Solution().minCost(3, p, r), (vector<int>{5, 11, 1}));
    }
    {
        vector<int> p = {7};
        vector<vector<int>> r;
        CHECK_EQ(Solution().minCost(1, p, r), (vector<int>{7}));
    }
    {
        // Go out on the cheap empty road, come back on the low-tax road.
        vector<int> p = {1000, 1, 500};
        vector<vector<int>> r = {{0, 1, 1, 100}, {0, 2, 10, 1}, {2, 1, 10, 1}};
        CHECK_EQ(Solution().minCost(3, p, r), (vector<int>{1 + 20 + 1, 1, 21}));
    }

    for (int iter = 0; iter < 1500; ++iter) {
        const int n = test::rand_int(1, 7);
        vector<int> p(n);
        for (int& x : p) x = test::rand_int(1, 60);
        vector<vector<int>> r;
        for (int u = 0; u < n; ++u)
            for (int v = u + 1; v < n; ++v)
                if (test::rand_int(0, 2) == 0) r.push_back({u, v, test::rand_int(1, 10), test::rand_int(1, 5)});
        CHECK_EQ(Solution().minCost(n, p, r), brute(n, p, r));
    }

    const int n = 1000;
    vector<int> p(n);
    for (int& x : p) x = 1000000000 - test::rand_int(0, 1000);
    vector<vector<int>> r;
    set<pair<int, int>> used;
    for (int i = 1; i < n; ++i) {
        r.push_back({i - 1, i, 1, 1});
        used.insert({i - 1, i});
    }
    while ((int)r.size() < 2000) {
        int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
        if (u == v) continue;
        if (u > v) swap(u, v);
        if (!used.insert({u, v}).second) continue;
        r.push_back({u, v, test::rand_int(1, 100), test::rand_int(1, 100)});
    }
    vector<int> out;
    const double ms = test::elapsed_ms([&] { out = Solution().minCost(n, p, r); });
    CHECK_EQ((int)out.size(), n);
    CHECK_FAST(ms, 3000.0);
    return test::finish("3928");
}
