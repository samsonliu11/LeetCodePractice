#include "test_util.h"

#include "../../C++/1521-find-a-value-of-a-mysterious-function-closest-to-target.cpp"

static int brute(const vector<int>& arr, int target) {
    int best = INT_MAX;
    for (size_t l = 0; l < arr.size(); ++l) {
        int value = arr[l];
        for (size_t r = l; r < arr.size(); ++r) best = min(best, abs((value &= arr[r]) - target));
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> arr, int target) {
        return Solution().closestToTarget(arr, target);
    };
    CHECK_EQ(solve({9, 12, 3, 7, 15}, 5), 2);
    CHECK_EQ(solve({1000000, 1000000, 1000000}, 1), 999999);
    CHECK_EQ(solve({1, 2, 4, 8, 16}, 0), 0);
    for (int round = 0; round < 2000; ++round) {
        const int top = round % 2 ? 40 : 1000000;
        const auto arr = test::rand_ints(test::rand_int(1, 12), 1, top);
        const int target = test::rand_int(0, 2 * top);
        CHECK_EQ(solve(arr, target), brute(arr, target));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(100000, 1), 10000000), 9999999);
        CHECK(solve(test::rand_ints(100000, 900000, 1000000), 524288) >= 0);
    }), 300);
    return test::finish("1521");
}
