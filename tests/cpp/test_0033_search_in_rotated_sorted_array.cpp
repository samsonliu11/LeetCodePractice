#include "test_util.h"
#include "../../C++/0033-search-in-rotated-sorted-array.cpp"

static int linear_search(const vector<int>& nums, int target) {
    const auto it = find(nums.begin(), nums.end(), target);
    return it == nums.end() ? -1 : static_cast<int>(it - nums.begin());
}

static vector<int> rotated(vector<int> sorted_values, int shift) {
    rotate(sorted_values.begin(), sorted_values.begin() + shift, sorted_values.end());
    return sorted_values;
}

int main() {
    {
        vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
        CHECK_EQ(Solution().search(nums, 0), 4);
        CHECK_EQ(Solution().search(nums, 3), -1);
    }
    {
        vector<int> nums = {1};
        CHECK_EQ(Solution().search(nums, 0), -1);
        CHECK_EQ(Solution().search(nums, 1), 0);
    }

    for (int n = 1; n <= 9; ++n) {
        vector<int> base(n);
        for (int i = 0; i < n; ++i) base[i] = 2 * i;
        for (int shift = 0; shift < n; ++shift) {
            vector<int> nums = rotated(base, shift);
            for (int target = -2; target <= 2 * n; ++target) {
                CHECK_EQ(Solution().search(nums, target), linear_search(nums, target));
            }
        }
    }

    for (int iter = 0; iter < 3000; ++iter) {
        set<int> unique_values;
        const int n = test::rand_int(1, 60);
        while (static_cast<int>(unique_values.size()) < n) unique_values.insert(test::rand_int(-10000, 10000));
        vector<int> nums = rotated(vector<int>(unique_values.begin(), unique_values.end()), test::rand_int(0, n - 1));
        const int target = test::rand_int(0, 1) ? nums[test::rand_int(0, n - 1)] : test::rand_int(-10000, 10000);
        CHECK_EQ(Solution().search(nums, target), linear_search(nums, target));
    }

    vector<int> big(5000);
    iota(big.begin(), big.end(), -2500);
    big = rotated(big, 1234);
    CHECK_EQ(Solution().search(big, big[4999]), 4999);
    CHECK_EQ(Solution().search(big, big[0]), 0);
    CHECK_EQ(Solution().search(big, 10000), -1);

    return test::finish("0033");
}
