#include "test_util.h"
#include "../../C++/0315-count-of-smaller-numbers-after-self.cpp"

static vector<int> brute(const vector<int>& nums) {
    vector<int> out(nums.size(), 0);
    for (size_t i = 0; i < nums.size(); ++i)
        for (size_t j = i + 1; j < nums.size(); ++j)
            if (nums[j] < nums[i]) ++out[i];
    return out;
}

int main() {
    vector<int> a = {5, 2, 6, 1};
    CHECK_EQ(Solution().countSmaller(a), (vector<int>{2, 1, 1, 0}));
    vector<int> b = {-1};
    CHECK_EQ(Solution().countSmaller(b), (vector<int>{0}));
    vector<int> c = {-1, -1};
    CHECK_EQ(Solution().countSmaller(c), (vector<int>{0, 0}));

    vector<int> bounds = {10000, -10000, 10000, -10000, 0};
    CHECK_EQ(Solution().countSmaller(bounds), (vector<int>{3, 0, 2, 0, 0}));
    vector<int> desc = {4, 3, 2, 1, 0};
    CHECK_EQ(Solution().countSmaller(desc), (vector<int>{4, 3, 2, 1, 0}));

    for (int iter = 0; iter < 3000; ++iter) {
        const int n = test::rand_int(1, 40);
        const int range = test::rand_int(1, 10000);
        vector<int> nums(n);
        for (int& x : nums) x = test::rand_int(-range, range);
        vector<int> copy = nums;
        CHECK_EQ(Solution().countSmaller(copy), brute(nums));
    }

    vector<int> big(100000);
    for (int i = 0; i < 100000; ++i) big[i] = 10000 - (i % 20001);
    vector<int> got;
    const double ms = test::elapsed_ms([&] { got = Solution().countSmaller(big); });
    long long total = 0;
    for (int x : got) total += x;
    CHECK(total > 0);
    CHECK_EQ(got[0], 99999 - 4);
    CHECK_FAST(ms, 2000);

    return test::finish("0315");
}
