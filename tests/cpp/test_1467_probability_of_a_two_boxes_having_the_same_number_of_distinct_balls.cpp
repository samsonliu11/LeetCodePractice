#include "test_util.h"

#include "../../C++/1467-probability-of-a-two-boxes-having-the-same-number-of-distinct-balls.cpp"

// Enumerates which individual balls go to the first box.
static double brute(const vector<int>& balls) {
    vector<int> color;
    for (size_t i = 0; i < balls.size(); ++i) color.insert(color.end(), balls[i], static_cast<int>(i));
    const int total = color.size();
    int even = 0, all = 0;
    for (int mask = 0; mask < 1 << total; ++mask) {
        if (static_cast<int>(bitset<16>(mask).count()) != total / 2) continue;
        set<int> kinds[2];
        for (int i = 0; i < total; ++i) kinds[mask >> i & 1].insert(color[i]);
        even += kinds[0].size() == kinds[1].size();
        ++all;
    }
    return static_cast<double>(even) / all;
}

int main() {
    const auto solve = [](vector<int> balls) { return Solution().getProbability(balls); };
    CHECK(abs(solve({1, 1}) - 1.0) < 1e-5);
    CHECK(abs(solve({2, 1, 1}) - 0.66667) < 1e-5);
    CHECK(abs(solve({1, 2, 1, 2}) - 0.6) < 1e-5);
    for (int round = 0; round < 150; ++round) {
        auto balls = test::rand_ints(test::rand_int(1, 4), 1, 3);
        if (accumulate(balls.begin(), balls.end(), 0) % 2) ++balls[0];
        CHECK(abs(solve(balls) - brute(balls)) < 1e-9);
    }
    const double most = solve({6, 6, 6, 6, 6, 6, 6, 6});
    CHECK(abs(most - 0.8557108876701283) < 1e-9);  // from exact fractions
    CHECK(abs(solve({6, 6, 6, 6, 6, 6}) - 0.90327) < 1e-5);
    return test::finish("1467");
}
