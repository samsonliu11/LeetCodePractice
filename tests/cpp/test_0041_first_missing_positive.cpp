#include "test_util.h"

#include "../../C++/0041-first-missing-positive.cpp"

static int brute(const vector<int>& nums) {
    const set<int> present(nums.begin(), nums.end());
    int answer = 1;
    while (present.count(answer)) ++answer;
    return answer;
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().firstMissingPositive(nums); };
    CHECK_EQ(solve({1, 2, 0}), 3);
    CHECK_EQ(solve({3, 4, -1, 1}), 2);
    CHECK_EQ(solve({7, 8, 9, 11, 12}), 1);
    CHECK_EQ(solve({1, 1}), 2);
    CHECK_EQ(solve({INT_MIN, INT_MAX, 1}), 2);
    for (int round = 0; round < 20000; ++round) {
        vector<int> nums(test::rand_int(1, 8));
        for (int& num : nums) num = test::rand_int(-2, 9);
        CHECK_EQ(solve(nums), brute(nums));
    }
    vector<int> large(100000);
    iota(large.rbegin(), large.rend(), 1);
    CHECK_EQ(solve(large), 100001);
    rotate(large.begin(), large.begin() + 1, large.end());
    CHECK_EQ(solve(large), 100001);
    return test::finish("0041");
}
