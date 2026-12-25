#include "test_util.h"

#include "../../C++/0956-tallest-billboard.cpp"

static int brute(const vector<int>& rods, size_t i, int left, int right) {
    if (i == rods.size()) return left == right ? left : 0;
    return max({brute(rods, i + 1, left, right), brute(rods, i + 1, left + rods[i], right),
                brute(rods, i + 1, left, right + rods[i])});
}

int main() {
    const auto solve = [](vector<int> rods) { return Solution().tallestBillboard(rods); };
    CHECK_EQ(solve({1, 2, 3, 6}), 6);
    CHECK_EQ(solve({1, 2, 3, 4, 5, 6}), 10);
    CHECK_EQ(solve({1, 2}), 0);
    for (int round = 0; round < 600; ++round) {
        const auto rods = test::rand_ints(test::rand_int(1, 8), 1, 15);
        CHECK_EQ(solve(rods), brute(rods, 0, 0, 0));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<int>(20, 250)), 2500); }), 20);
    return test::finish("0956");
}
