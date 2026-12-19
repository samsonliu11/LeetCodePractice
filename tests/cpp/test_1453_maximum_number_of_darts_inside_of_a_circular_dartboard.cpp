#include "test_util.h"
#include "../../C++/1453-maximum-number-of-darts-inside-of-a-circular-dartboard.cpp"

static int count_inside(const vector<vector<int>>& d, double cx, double cy, int r) {
    int count = 0;
    for (const auto& p : d) count += hypot(p[0] - cx, p[1] - cy) <= r + 1e-7;
    return count;
}

// Optimal circles can be shifted until two darts lie on the boundary (or it is centered on one).
static int brute(const vector<vector<int>>& d, int r) {
    int best = 0;
    const int n = d.size();
    for (int i = 0; i < n; ++i) {
        best = max(best, count_inside(d, d[i][0], d[i][1], r));
        for (int j = i + 1; j < n; ++j) {
            const double mx = (d[i][0] + d[j][0]) / 2.0, my = (d[i][1] + d[j][1]) / 2.0;
            const double dx = d[j][0] - d[i][0], dy = d[j][1] - d[i][1];
            const double half = hypot(dx, dy) / 2.0;
            if (half > r) continue;
            const double h = sqrt(max(0.0, 1.0 * r * r - half * half));
            const double ux = -dy / (2 * half), uy = dx / (2 * half);
            best = max(best, count_inside(d, mx + ux * h, my + uy * h, r));
            best = max(best, count_inside(d, mx - ux * h, my - uy * h, r));
        }
    }
    return best;
}

static int run(vector<vector<int>> d, int r) { return Solution().numPoints(d, r); }

int main() {
    CHECK_EQ(run({{-2, 0}, {2, 0}, {0, 2}, {0, -2}}, 2), 4);
    CHECK_EQ(run({{-3, 0}, {3, 0}, {2, 6}, {5, 4}, {0, 9}, {7, 8}}, 5), 5);

    CHECK_EQ(run({{0, 0}}, 1), 1);
    CHECK_EQ(run({{0, 0}, {3, 0}}, 1), 1);
    CHECK_EQ(run({{0, 0}, {2, 0}}, 1), 2);
    CHECK_EQ(run({{-10000, -10000}, {10000, 10000}}, 5000), 1);
    CHECK_EQ(run({{1, 2}, {3, 5}, {1, -1}, {2, 3}, {4, 1}, {1, 3}}, 2), 4);

    for (int iter = 0; iter < 1500; ++iter) {
        const int span = iter % 2 ? 6 : 40;
        set<pair<int, int>> pts;
        const int n = test::rand_int(1, 25);
        while (static_cast<int>(pts.size()) < n) pts.insert({test::rand_int(-span, span), test::rand_int(-span, span)});
        vector<vector<int>> d;
        for (auto [x, y] : pts) d.push_back({x, y});
        const int r = test::rand_int(1, span / 2 + 1);
        CHECK_EQ(run(d, r), brute(d, r));
    }

    set<pair<int, int>> pts;
    while (pts.size() < 100) pts.insert({test::rand_int(-10000, 10000), test::rand_int(-10000, 10000)});
    vector<vector<int>> big;
    for (auto [x, y] : pts) big.push_back({x, y});
    int a = 0, b = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 30; ++rep) {
            a = run(big, 5000);
            b = run(big, 1);
        }
    });
    CHECK_EQ(a, brute(big, 5000));
    CHECK_EQ(b, 1);
    CHECK_FAST(ms, 1500.0);

    return test::finish("1453");
}
