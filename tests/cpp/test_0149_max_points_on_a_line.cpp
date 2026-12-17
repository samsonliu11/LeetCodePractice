#include "test_util.h"
#include "../../C++/0149-max-points-on-a-line.cpp"

// Cubic reference: for every pair, count points with zero cross product.
static int brute(const vector<vector<int>>& p) {
    const int n = p.size();
    if (n <= 2) return n;
    int best = 2;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int count = 0;
            for (int k = 0; k < n; ++k) {
                const long long cross =
                    1LL * (p[j][0] - p[i][0]) * (p[k][1] - p[i][1]) -
                    1LL * (p[j][1] - p[i][1]) * (p[k][0] - p[i][0]);
                if (cross == 0) ++count;
            }
            best = max(best, count);
        }
    }
    return best;
}

static vector<vector<int>> random_points(int n, int range) {
    set<pair<int, int>> seen;
    vector<vector<int>> pts;
    while (static_cast<int>(pts.size()) < n) {
        const int x = test::rand_int(-range, range), y = test::rand_int(-range, range);
        if (seen.insert({x, y}).second) pts.push_back({x, y});
    }
    return pts;
}

int main() {
    vector<vector<int>> a = {{1, 1}, {2, 2}, {3, 3}};
    CHECK_EQ(Solution().maxPoints(a), 3);
    vector<vector<int>> b = {{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}};
    CHECK_EQ(Solution().maxPoints(b), 4);

    vector<vector<int>> single = {{0, 0}};
    CHECK_EQ(Solution().maxPoints(single), 1);
    vector<vector<int>> two = {{-10000, -10000}, {10000, 10000}};
    CHECK_EQ(Solution().maxPoints(two), 2);
    vector<vector<int>> vertical = {{5, -3}, {5, 7}, {5, 0}, {1, 1}};
    CHECK_EQ(Solution().maxPoints(vertical), 3);
    vector<vector<int>> horizontal = {{-4, 2}, {9, 2}, {0, 2}, {0, 0}, {1, 1}};
    CHECK_EQ(Solution().maxPoints(horizontal), 3);
    vector<vector<int>> extreme = {{-10000, 10000}, {0, 0}, {10000, -10000}, {9999, -10000}};
    CHECK_EQ(Solution().maxPoints(extreme), 3);

    for (int iter = 0; iter < 2000; ++iter) {
        const int range = test::rand_int(1, 6);
        const int n = test::rand_int(1, min(25, (2 * range + 1) * (2 * range + 1)));
        auto pts = random_points(n, range);
        CHECK_EQ(Solution().maxPoints(pts), brute(pts));
    }

    auto big = random_points(300, 10000);
    for (int i = 0; i < 150; ++i) big[i] = {i * 37 - 5000, i * 61 - 9000};
    set<pair<int, int>> uniq;
    for (auto& p : big) uniq.insert({p[0], p[1]});
    if (uniq.size() == big.size()) {
        int got = 0;
        const double ms = test::elapsed_ms([&] {
            for (int rep = 0; rep < 20; ++rep) got = Solution().maxPoints(big);
        });
        CHECK(got >= 150);
        CHECK_FAST(ms, 3000);
    }

    return test::finish("0149");
}
