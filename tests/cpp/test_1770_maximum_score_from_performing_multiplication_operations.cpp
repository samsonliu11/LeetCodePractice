#include "test_util.h"

#include "../../C++/1770-maximum-score-from-performing-multiplication-operations.cpp"

static int solve(vector<int> nums, vector<int> multipliers) {
    return Solution().maximumScore(nums, multipliers);
}

static int brute(deque<int> nums, const vector<int>& by, size_t op) {
    if (op == by.size()) return 0;
    const int front = nums.front(), back = nums.back();
    auto rest = nums;
    rest.pop_front();
    nums.pop_back();
    return max(front * by[op] + brute(rest, by, op + 1), back * by[op] + brute(nums, by, op + 1));
}

int main() {
    CHECK_EQ(solve({1, 2, 3}, {3, 2, 1}), 14);
    CHECK_EQ(solve({-5, -3, -3, -2, 7, 1}, {-10, -5, 3, 4, 6}), 102);
    for (int round = 0; round < 500; ++round) {
        const int m = test::rand_int(1, 7);
        const auto nums = test::rand_ints(test::rand_int(m, m + 3), -9, 9), by = test::rand_ints(m, -9, 9);
        CHECK_EQ(solve(nums, by), brute({nums.begin(), nums.end()}, by, 0));
    }
    CHECK_EQ(solve(vector<int>(100000, -1000), vector<int>(300, -1000)), 300000000);
    return test::finish("1770");
}
