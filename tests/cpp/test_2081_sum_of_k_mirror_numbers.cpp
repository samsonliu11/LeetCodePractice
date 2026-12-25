#include "test_util.h"

#include "../../C++/2081-sum-of-k-mirror-numbers.cpp"

static long long solve(int k, int n) {
    return Solution().kMirror(k, n);
}

int main() {
    CHECK_EQ(solve(2, 5), 25LL);
    CHECK_EQ(solve(3, 7), 499LL);
    CHECK_EQ(solve(7, 17), 20379000LL);
    const auto palindrome = [](int x, int base) {
        vector<int> d;
        for (; x; x /= base) d.push_back(x % base);
        return equal(d.begin(), d.end(), d.rbegin());
    };
    for (int k = 2; k <= 9; ++k) {
        long long sum = 0;
        for (int x = 1, n = 0; x <= 200000 && n < 30; ++x) {
            if (!palindrome(x, 10) || !palindrome(x, k)) continue;
            sum += x;
            CHECK_EQ(solve(k, ++n), sum);
        }
    }
    CHECK_FAST(test::elapsed_ms([&] { for (int k = 2; k <= 9; ++k) CHECK(solve(k, 30) > 0); }), 1500);
    return test::finish("2081");
}
