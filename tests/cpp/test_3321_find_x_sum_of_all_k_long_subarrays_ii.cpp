#include "test_util.h"

#include "../../C++/3321-find-x-sum-of-all-k-long-subarrays-ii.cpp"

static vector<long long> brute(const vector<int>& nums, int k, int x) {
    vector<long long> answer;
    for (size_t i = 0; i + k <= nums.size(); ++i) {
        map<int, int> count;
        for (int j = 0; j < k; ++j) ++count[nums[i + j]];
        vector<pair<long long, long long>> ranked;
        for (const auto& [value, times] : count) ranked.push_back({times, value});
        sort(ranked.rbegin(), ranked.rend());
        long long sum = 0;
        for (size_t j = 0; j < ranked.size() && j < static_cast<size_t>(x); ++j) {
            sum += ranked[j].first * ranked[j].second;
        }
        answer.push_back(sum);
    }
    return answer;
}

int main() {
    const auto solve = [](vector<int> nums, int k, int x) {
        return Solution().findXSum(nums, k, x);
    };
    CHECK_EQ(solve({1, 1, 2, 2, 3, 4, 2, 3}, 6, 2), (vector<long long>{6, 10, 12}));
    CHECK_EQ(solve({3, 8, 7, 8, 7, 5}, 2, 2), (vector<long long>{11, 15, 15, 15, 12}));
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 15), k = test::rand_int(1, n), x = test::rand_int(1, k);
        const auto nums = test::rand_ints(n, 1, test::rand_int(1, 8));
        CHECK_EQ(solve(nums, k, x), brute(nums, k, x));
    }
    CHECK_EQ(solve(vector<int>(100000, 1000000000), 100000, 1), (vector<long long>{100000000000000}));
    for (int top : {300, 1000000000}) {
        const auto nums = test::rand_ints(100000, 1, top);
        CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(nums, 50000, 100).size(), size_t{50001}); }),
                   1500);
    }
    return test::finish("3321");
}
