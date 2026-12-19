#include "test_util.h"
#include "../../C++/0698-partition-to-k-equal-sum-subsets.cpp"

static bool assign(const vector<int>& nums, size_t i, vector<int>& buckets, int target) {
    if (i == nums.size()) {
        for (int b : buckets) {
            if (b != target) return false;
        }
        return true;
    }
    for (int& b : buckets) {
        if (b + nums[i] > target) continue;
        b += nums[i];
        if (assign(nums, i + 1, buckets, target)) return true;
        b -= nums[i];
    }
    return false;
}

static bool brute(const vector<int>& nums, int k) {
    const int total = accumulate(nums.begin(), nums.end(), 0);
    if (total % k) return false;
    vector<int> buckets(k, 0);
    return assign(nums, 0, buckets, total / k);
}

static vector<int> random_nums(int n, int maxv) {
    vector<int> nums;
    map<int, int> freq;
    while (static_cast<int>(nums.size()) < n) {
        const int x = test::rand_int(1, maxv);
        if (freq[x] == 4) continue;
        ++freq[x];
        nums.push_back(x);
    }
    return nums;
}

static bool run(vector<int> nums, int k) { return Solution().canPartitionKSubsets(nums, k); }

int main() {
    CHECK_EQ(run({4, 3, 2, 3, 5, 2, 1}, 4), true);
    CHECK_EQ(run({1, 2, 3, 4}, 3), false);

    CHECK_EQ(run({7}, 1), true);
    CHECK_EQ(run({1, 2, 3}, 1), true);
    CHECK_EQ(run({2, 2, 2, 2, 3, 3, 3, 3}, 4), true);
    CHECK_EQ(run({1, 1, 1, 1, 2, 2, 2, 2}, 3), true);
    CHECK_EQ(run({5, 1, 1, 1}, 2), false);
    CHECK_EQ(run({10000, 10000, 10000, 10000}, 4), true);

    for (int iter = 0; iter < 2000; ++iter) {
        const int n = test::rand_int(1, 9);
        const auto nums = random_nums(n, iter % 2 ? 4 : 8);
        const int k = test::rand_int(1, n);
        CHECK_EQ(run(nums, k), brute(nums, k));
    }

    // Target 15 is odd but only one odd value exists, so every grouping fails after wide search.
    vector<int> hard_no = {2, 2, 2, 2, 4, 4, 4, 4, 6, 6, 6, 6, 8, 8, 8, 3};
    vector<int> yes;
    for (int v = 1; v <= 8; ++v) {
        yes.push_back(v);
        yes.push_back(17 - v);
    }
    bool a = true, b = false;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 5; ++rep) {
            a = run(hard_no, 5);
            b = run(yes, 8);
        }
    });
    CHECK_EQ(a, false);
    CHECK_EQ(b, true);
    CHECK_FAST(ms, 2000.0);

    return test::finish("0698");
}
