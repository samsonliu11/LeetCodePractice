#include "test_util.h"
#include "../../C++/3594-minimum-time-to-transport-all-individuals.cpp"

// Bellman-Ford style relaxation over the explicit state graph, enumerating groups naively.
static double brute(int n, int k, int m, const vector<int>& time, const vector<double>& mul) {
    const int full = (1 << n) - 1;
    vector<vector<array<double, 2>>> best(full + 1, vector<array<double, 2>>(m, {1e18, 1e18}));
    best[0][0][0] = 0.0;
    auto step = [&](int stage, double d) { return (stage + (int)floor(d + 1e-9)) % m; };
    for (bool changed = true; changed;) {
        changed = false;
        for (int mask = 0; mask <= full; ++mask) {
            for (int st = 0; st < m; ++st) {
                const double here = best[mask][st][0];
                if (here < 1e17 && mask != full) {
                    for (int g = 1; g <= full; ++g) {
                        if ((g & mask) || __builtin_popcount(g) > k) continue;
                        int mx = 0;
                        for (int i = 0; i < n; ++i)
                            if (g >> i & 1) mx = max(mx, time[i]);
                        const double c = mx * mul[st];
                        double& to = best[mask | g][step(st, c)][1];
                        if (here + c < to - 1e-12) to = here + c, changed = true;
                    }
                }
                const double there = best[mask][st][1];
                if (there < 1e17 && mask != full) {
                    for (int r = 0; r < n; ++r) {
                        if (!(mask >> r & 1)) continue;
                        const double c = time[r] * mul[st];
                        double& to = best[mask ^ (1 << r)][step(st, c)][0];
                        if (there + c < to - 1e-12) to = there + c, changed = true;
                    }
                }
            }
        }
    }
    double ans = 1e18;
    for (int st = 0; st < m; ++st) ans = min(ans, best[full][st][1]);
    return ans > 1e17 ? -1.0 : ans;
}

static bool near(double a, double b) { return fabs(a - b) < 1e-6; }

int main() {
    {
        vector<int> t = {5};
        vector<double> mu = {1.0, 1.3};
        CHECK(near(Solution().minTime(1, 1, 2, t, mu), 5.0));
    }
    {
        vector<int> t = {2, 5, 8};
        vector<double> mu = {1.0, 1.5, 0.75};
        CHECK(near(Solution().minTime(3, 2, 3, t, mu), 14.5));
    }
    {
        vector<int> t = {10, 10};
        vector<double> mu = {2.0, 2.0};
        CHECK(near(Solution().minTime(2, 1, 2, t, mu), -1.0));
    }
    {
        vector<int> t = {7, 3};
        vector<double> mu = {0.5};
        CHECK(near(Solution().minTime(2, 5, 1, t, mu), 3.5));
    }

    for (int iter = 0; iter < 400; ++iter) {
        const int n = test::rand_int(1, 5), k = test::rand_int(1, 5), m = test::rand_int(1, 5);
        vector<int> t(n);
        for (int& x : t) x = test::rand_int(1, 100);
        vector<double> mu(m);
        for (double& x : mu) x = test::rand_int(50, 200) / 100.0;
        CHECK(near(Solution().minTime(n, k, m, t, mu), brute(n, k, m, t, mu)));
    }

    vector<int> t(12);
    for (int& x : t) x = test::rand_int(1, 100);
    vector<double> mu = {1.37, 0.5, 2.0, 0.93, 1.11};
    double out = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 3; ++rep) out = Solution().minTime(12, 5, 5, t, mu);
    });
    CHECK(out > 0);
    CHECK_FAST(ms, 3000.0);
    return test::finish("3594");
}
