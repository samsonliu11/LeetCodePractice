#include "test_util.h"

#include "../../C++/1655-distribute-repeating-integers.cpp"

static bool brute(map<int, int>& stock, const vector<int>& quantity, size_t i) {
    if (i == quantity.size()) return true;
    for (auto& [value, amount] : stock) {
        if (amount < quantity[i]) continue;
        amount -= quantity[i];
        const bool done = brute(stock, quantity, i + 1);
        amount += quantity[i];
        if (done) return true;
    }
    return false;
}

int main() {
    const auto solve = [](vector<int> nums, vector<int> quantity) {
        return Solution().canDistribute(nums, quantity);
    };
    CHECK_EQ(solve({1, 2, 3, 4}, {2}), false);
    CHECK_EQ(solve({1, 2, 3, 3}, {2}), true);
    CHECK_EQ(solve({1, 1, 2, 2}, {2, 2}), true);
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 16), 1, 5);
        const auto quantity = test::rand_ints(test::rand_int(1, 5), 1, 5);
        map<int, int> stock;
        for (int num : nums) ++stock[num];
        CHECK_EQ(solve(nums, quantity), brute(stock, quantity, 0));
    }
    vector<int> nums(100000);
    for (int i = 0; i < 100000; ++i) nums[i] = i % 50 + 1;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(nums, vector<int>(10, 2000)));
        CHECK(!solve(nums, {2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2001}));
    }), 100);
    return test::finish("1655");
}
