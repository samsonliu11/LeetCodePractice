#include "test_util.h"
#include "../../C++/0952-largest-component-size-by-common-factor.cpp"

static int brute(const vector<int>& nums) {
    const int n = nums.size();
    vector<int> seen(n, 0);
    int best = 0;
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        int count = 0;
        vector<int> stack = {s};
        seen[s] = 1;
        while (!stack.empty()) {
            const int u = stack.back();
            stack.pop_back();
            ++count;
            for (int v = 0; v < n; ++v) {
                if (!seen[v] && gcd(nums[u], nums[v]) > 1) {
                    seen[v] = 1;
                    stack.push_back(v);
                }
            }
        }
        best = max(best, count);
    }
    return best;
}

static int run(vector<int> nums) { return Solution().largestComponentSize(nums); }

int main() {
    CHECK_EQ(run({4, 6, 15, 35}), 4);
    CHECK_EQ(run({20, 50, 9, 63}), 2);
    CHECK_EQ(run({2, 3, 6, 7, 4, 12, 21, 39}), 8);

    CHECK_EQ(run({1}), 1);
    CHECK_EQ(run({1, 2, 3, 5, 7}), 1);
    CHECK_EQ(run({99991, 2, 3}), 1);
    CHECK_EQ(run({6, 35, 77, 2, 10}), 5);

    for (int iter = 0; iter < 2000; ++iter) {
        const int limit = iter % 2 ? 60 : 2000;
        vector<int> pool(limit);
        iota(pool.begin(), pool.end(), 1);
        shuffle(pool.begin(), pool.end(), test::rng());
        pool.resize(test::rand_int(1, 30));
        CHECK_EQ(run(pool), brute(pool));
    }

    vector<int> big(100000);
    iota(big.begin(), big.end(), 1);
    shuffle(big.begin(), big.end(), test::rng());
    big.resize(20000);
    vector<int> evens;
    for (int i = 1; i <= 20000; ++i) evens.push_back(2 * i);
    int a = 0, b = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 10; ++rep) {
            a = run(big);
            b = run(evens);
        }
    });
    CHECK(a > 10000);
    CHECK_EQ(b, 20000);
    CHECK_FAST(ms, 1500.0);

    return test::finish("0952");
}
