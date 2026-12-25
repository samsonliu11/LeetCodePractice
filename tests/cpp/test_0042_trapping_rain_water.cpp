#include "test_util.h"

#include "../../C++/0042-trapping-rain-water.cpp"

static int brute(const vector<int>& height) {
    int water = 0;
    for (size_t i = 0; i < height.size(); ++i) {
        const int left = *max_element(height.begin(), height.begin() + i + 1);
        const int right = *max_element(height.begin() + i, height.end());
        water += min(left, right) - height[i];
    }
    return water;
}

int main() {
    const auto solve = [](vector<int> height) { return Solution().trap(height); };
    CHECK_EQ(solve({0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}), 6);
    CHECK_EQ(solve({4, 2, 0, 3, 2, 5}), 9);
    for (int round = 0; round < 3000; ++round) {
        const auto height = test::rand_ints(test::rand_int(1, 12), 0, 8);
        CHECK_EQ(solve(height), brute(height));
    }
    vector<int> basin(20000);
    basin.front() = basin.back() = 100000;
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(basin), 1999800000); }), 20);
    return test::finish("0042");
}
