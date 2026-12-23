#include "test_util.h"

#include "../../C++/0287-find-the-duplicate-number.cpp"

int main() {
    const auto check = [](vector<int> nums, int expected) {
        const vector<int> original = nums;
        CHECK_EQ(Solution().findDuplicate(nums), expected);
        CHECK(nums == original);
    };
    check({1, 3, 4, 2, 2}, 2);
    check({3, 1, 3, 4, 2}, 3);
    check({3, 3, 3, 3, 3}, 3);
    check({1, 1}, 1);
    const auto random_case = [&](int n) {
        // The repeated value replaces a random number of the other values.
        vector<int> nums(n);
        iota(nums.begin(), nums.end(), 1);
        shuffle(nums.begin(), nums.end(), test::rng());
        const int duplicate = nums[0];
        for (int i = test::rand_int(0, n - 1); i > 0; --i) nums[i] = duplicate;
        nums.push_back(duplicate);
        shuffle(nums.begin(), nums.end(), test::rng());
        check(nums, duplicate);
    };
    for (int round = 0; round < 20000; ++round) random_case(test::rand_int(1, 10));
    for (int round = 0; round < 10; ++round) random_case(100000);
    return test::finish("0287");
}
