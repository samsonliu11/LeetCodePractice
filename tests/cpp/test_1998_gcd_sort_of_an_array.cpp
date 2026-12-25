#include "test_util.h"

#include "../../C++/1998-gcd-sort-of-an-array.cpp"

static bool brute(const vector<int>& nums) {
    set<vector<int>> seen{nums};
    vector<vector<int>> stack{nums};
    while (!stack.empty()) {
        auto now = stack.back();
        stack.pop_back();
        if (is_sorted(now.begin(), now.end())) return true;
        for (size_t i = 0; i < now.size(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                if (gcd(now[i], now[j]) == 1) continue;
                swap(now[i], now[j]);
                if (seen.insert(now).second) stack.push_back(now);
                swap(now[i], now[j]);
            }
        }
    }
    return false;
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().gcdSort(nums); };
    CHECK_EQ(solve({7, 21, 3}), true);
    CHECK_EQ(solve({5, 2, 6, 2}), false);
    CHECK_EQ(solve({10, 5, 9, 3, 15}), true);
    for (int round = 0; round < 500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 6), 2, 30);
        CHECK_EQ(solve(nums), brute(nums));
    }
    vector<int> even(30000);
    for (int i = 0; i < 30000; ++i) even[i] = 100000 - 2 * i;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(even));
        CHECK(!solve({99991, 2}));
    }), 100);
    return test::finish("1998");
}
