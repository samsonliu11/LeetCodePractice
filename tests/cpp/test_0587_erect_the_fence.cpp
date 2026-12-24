#include "test_util.h"

#include "../../C++/0587-erect-the-fence.cpp"

// A tree is on the fence iff some line through it keeps all trees on one side.
static vector<vector<int>> brute(const vector<vector<int>>& t) {
    if (t.size() == 1) return t;
    set<vector<int>> fence;
    for (const auto& a : t)
        for (const auto& b : t) {
            if (a == b) continue;
            bool left = true;
            for (const auto& c : t) left = left && (b[0] - a[0]) * (c[1] - a[1]) >= (b[1] - a[1]) * (c[0] - a[0]);
            if (!left) continue;
            fence.insert(a);
            fence.insert(b);
        }
    return {fence.begin(), fence.end()};
}

static vector<vector<int>> random_points(int count, int limit) {
    set<vector<int>> unique;
    while (static_cast<int>(unique.size()) < count) unique.insert(test::rand_ints(2, 0, limit));
    vector<vector<int>> points(unique.begin(), unique.end());
    shuffle(points.begin(), points.end(), test::rng());
    return points;
}

int main() {
    const auto solve = [](vector<vector<int>> trees) {
        auto fence = Solution().outerTrees(trees);
        sort(fence.begin(), fence.end());
        return fence;
    };
    CHECK_EQ(solve({{1, 1}, {2, 2}, {2, 0}, {2, 4}, {3, 3}, {4, 2}}), (vector<vector<int>>{{1, 1}, {2, 0}, {2, 4}, {3, 3}, {4, 2}}));
    CHECK_EQ(solve({{1, 2}, {2, 2}, {4, 2}}), (vector<vector<int>>{{1, 2}, {2, 2}, {4, 2}}));
    CHECK_EQ(solve({{5, 5}}), (vector<vector<int>>{{5, 5}}));
    for (int round = 0; round < 2000; ++round) {
        const int limit = test::rand_int(1, 8);
        const auto trees = random_points(test::rand_int(1, min(16, (limit + 1) * (limit + 1))), limit);
        CHECK_EQ(solve(trees), brute(trees));
    }
    const auto large = random_points(3000, 100);
    CHECK_FAST(test::elapsed_ms([&] { solve(large); }), 50);
    return test::finish("0587");
}
