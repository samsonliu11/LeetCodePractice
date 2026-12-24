#include "test_util.h"

#include "../../C++/0084-largest-rectangle-in-histogram.cpp"

static int brute(const vector<int>& heights) {
    int best = 0;
    for (size_t l = 0; l < heights.size(); ++l)
        for (size_t r = l, low = INT_MAX; r < heights.size(); ++r) {
            low = min<size_t>(low, heights[r]);
            best = max(best, static_cast<int>(low * (r - l + 1)));
        }
    return best;
}

int main() {
    const auto solve = [](vector<int> heights) { return Solution().largestRectangleArea(heights); };
    CHECK_EQ(solve({2, 1, 5, 6, 2, 3}), 10);
    CHECK_EQ(solve({2, 4}), 4);
    CHECK_EQ(solve({0}), 0);
    for (int round = 0; round < 3000; ++round) {
        const auto heights = test::rand_ints(test::rand_int(1, 20), 0, round % 2 ? 4 : 10000);
        CHECK_EQ(solve(heights), brute(heights));
    }
    vector<int> ramp(100000);
    for (int i = 0; i < 100000; ++i) ramp[i] = i / 10;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(100000, 10000)), 1000000000);
        CHECK_EQ(solve(ramp), 250000000);
    }), 50);
    return test::finish("0084");
}
