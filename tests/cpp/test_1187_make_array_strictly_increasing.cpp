#include "test_util.h"

#include "../../C++/1187-make-array-strictly-increasing.cpp"

static int brute(const vector<int>& a, const vector<int>& b, size_t i, int last) {
    if (i == a.size()) return 0;
    int best = a[i] > last ? brute(a, b, i + 1, a[i]) : INT_MAX / 2;
    for (int value : b) {
        if (value > last) best = min(best, 1 + brute(a, b, i + 1, value));
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> arr1, vector<int> arr2) {
        return Solution().makeArrayIncreasing(arr1, arr2);
    };
    CHECK_EQ(solve({1, 5, 3, 6, 7}, {1, 3, 2, 4}), 1);
    CHECK_EQ(solve({1, 5, 3, 6, 7}, {4, 3, 1}), 2);
    CHECK_EQ(solve({1, 5, 3, 6, 7}, {1, 6, 3, 3}), -1);
    for (int round = 0; round < 2000; ++round) {
        const auto a = test::rand_ints(test::rand_int(1, 7), 0, 12);
        const auto b = test::rand_ints(test::rand_int(1, 6), 0, 12);
        const int expected = brute(a, b, 0, -1);
        CHECK_EQ(solve(a, b), expected >= INT_MAX / 2 ? -1 : expected);
    }
    vector<int> falling(2000), rising(2000);
    iota(rising.begin(), rising.end(), 999998001);
    copy(rising.rbegin(), rising.rend(), falling.begin());
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(falling, rising), 2000);
        CHECK_EQ(solve(rising, rising), 0);
        CHECK_EQ(solve(vector<int>(2000, 5), {5}), -1);
    }), 200);
    return test::finish("1187");
}
