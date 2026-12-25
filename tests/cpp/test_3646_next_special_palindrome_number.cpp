#include "test_util.h"

#include "../../C++/3646-next-special-palindrome-number.cpp"

static long long solve(long long n) {
    return Solution().specialPalindrome(n);
}

int main() {
    CHECK_EQ(solve(2LL), 22LL);
    CHECK_EQ(solve(33LL), 212LL);
    vector<int> special;
    for (int x = 1; x < 1000000; ++x) {
        const string s = to_string(x);
        if (!equal(s.begin(), s.end(), s.rbegin())) continue;
        if (all_of(s.begin(), s.end(), [&](char c) { return count(s.begin(), s.end(), c) == c - '0'; })) special.push_back(x);
    }
    for (size_t i = 0; i < special.size(); ++i) {
        CHECK_EQ(solve(special[i] - 1), static_cast<long long>(special[i]));
        if (i) CHECK_EQ(solve(special[i - 1]), static_cast<long long>(special[i]));
    }
    CHECK_EQ(solve(0), 1LL);
    CHECK(solve(1000000000000000LL) > 1000000000000000LL);
    return test::finish("3646");
}
