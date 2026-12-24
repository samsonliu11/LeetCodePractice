#include "test_util.h"

#include "../../C++/0689-maximum-sum-of-3-non-overlapping-subarrays.cpp"

static vector<int> brute(const vector<int>& nums, int k) {
    const int n = nums.size();
    const auto sum = [&](int i) { return accumulate(nums.begin() + i, nums.begin() + i + k, 0LL); };
    long long best = -1;
    vector<int> answer;
    for (int a = 0; a + 3 * k <= n; ++a)
        for (int b = a + k; b + 2 * k <= n; ++b)
            for (int c = b + k; c + k <= n; ++c)
                if (const long long total = sum(a) + sum(b) + sum(c); total > best) {
                    best = total;
                    answer = {a, b, c};
                }
    return answer;
}

int main() {
    const auto solve = [](vector<int> nums, int k) { return Solution().maxSumOfThreeSubarrays(nums, k); };
    CHECK_EQ(solve({1, 2, 1, 2, 6, 7, 5, 1}, 2), (vector<int>{0, 3, 5}));
    CHECK_EQ(solve({1, 2, 1, 2, 1, 2, 1, 2, 1}, 2), (vector<int>{0, 2, 4}));
    CHECK_EQ(solve({5, 5, 5}, 1), (vector<int>{0, 1, 2}));
    for (int round = 0; round < 3000; ++round) {
        const int k = test::rand_int(1, 4);
        const auto nums = test::rand_ints(test::rand_int(3 * k, 3 * k + 8), 1, round % 3 ? 3 : 65535);
        CHECK_EQ(solve(nums, k), brute(nums, k));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(20000, 65535), 6666), (vector<int>{0, 6666, 13332}));
    }), 10);
    return test::finish("0689");
}
