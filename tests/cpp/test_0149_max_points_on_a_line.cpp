#include "test_util.h"

#include "../../C++/0149-max-points-on-a-line.cpp"

static int brute(const vector<vector<int>>& p) {
    const int n = p.size();
    int best = min(n, 2);
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            int on = 0;
            for (int k = 0; k < n; ++k)
                on += static_cast<long long>(p[j][0] - p[i][0]) * (p[k][1] - p[i][1]) ==
                      static_cast<long long>(p[j][1] - p[i][1]) * (p[k][0] - p[i][0]);
            best = max(best, on);
        }
    return best;
}

static vector<vector<int>> random_points(int count, int limit) {
    set<vector<int>> unique;
    while (static_cast<int>(unique.size()) < count) unique.insert(test::rand_ints(2, -limit, limit));
    vector<vector<int>> points(unique.begin(), unique.end());
    shuffle(points.begin(), points.end(), test::rng());
    return points;
}

int main() {
    const auto solve = [](vector<vector<int>> points) { return Solution().maxPoints(points); };
    CHECK_EQ(solve({{1, 1}, {2, 2}, {3, 3}}), 3);
    CHECK_EQ(solve({{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}}), 4);
    CHECK_EQ(solve({{0, 0}}), 1);
    // Slopes that collide in single precision but differ exactly.
    CHECK_EQ(solve({{-10000, -10000}, {9999, 9998}, {10000, 9999}}), 2);
    for (int round = 0; round < 1500; ++round) {
        const auto points = random_points(test::rand_int(1, 20), round % 2 ? 3 : 10000);
        CHECK_EQ(solve(points), brute(points));
    }
    const auto large = random_points(300, 10000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(large), brute(large)); }), 200);
    return test::finish("0149");
}
