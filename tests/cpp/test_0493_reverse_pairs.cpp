#include "test_util.h"
#include "../../C++/0493-reverse-pairs.cpp"

static int brute(const vector<int>& nums) {
    int count = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        for (size_t j = i + 1; j < nums.size(); ++j) count += nums[i] > 2LL * nums[j];
    }
    return count;
}

static int run(vector<int> nums) { return Solution().reversePairs(nums); }

int main() {
    CHECK_EQ(run({1, 3, 2, 3, 1}), 2);
    CHECK_EQ(run({2, 4, 3, 5, 1}), 3);

    CHECK_EQ(run({7}), 0);
    CHECK_EQ(run({INT_MAX, INT_MAX, -1, -1}), 5);
    CHECK_EQ(run({INT_MIN, INT_MIN}), 1);
    CHECK_EQ(run({-5, -3}), 1);
    CHECK_EQ(run({INT_MAX, INT_MIN}), 1);
    CHECK_EQ(run({0, 0, 0}), 0);

    for (int iter = 0; iter < 3000; ++iter) {
        vector<int> nums(test::rand_int(1, 40));
        const int range = iter % 3 == 0 ? 5 : (iter % 3 == 1 ? 1000 : INT_MAX);
        for (int& x : nums) x = test::rand_int(-range - (range == INT_MAX ? 1 : 0), range);
        CHECK_EQ(run(nums), brute(nums));
    }

    vector<int> desc(50000), rnd(50000);
    for (int i = 0; i < 50000; ++i) desc[i] = 50000 - i;
    for (int& x : rnd) x = test::rand_int(INT_MIN, INT_MAX);
    int answer = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 10; ++rep) {
            answer = run(desc);
            run(rnd);
        }
    });
    long long expected = 0;
    // For value v, count values w < v / 2 with w in [1, 50000]: those are (v - 1) / 2.
    for (int v = 1; v <= 50000; ++v) expected += (v - 1) / 2;
    CHECK_EQ(static_cast<long long>(answer), expected);
    CHECK_FAST(ms, 1500.0);

    return test::finish("0493");
}
