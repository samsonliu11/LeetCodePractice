#include "test_util.h"

#include "../../C++/1960-maximum-product-of-the-length-of-two-palindromic-substrings.cpp"

static long long solve(string s) {
    return Solution().maxProduct(s);
}

int main() {
    CHECK_EQ(solve("ababbb"), 9LL);
    CHECK_EQ(solve("zaaaxbbby"), 9LL);
    for (int round = 0; round < 2000; ++round) {
        const string s = test::rand_string(test::rand_int(2, 14), round % 2 ? "ab" : "abc");
        const int n = static_cast<int>(s.size());
        vector<pair<int, int>> odd;
        for (int l = 0; l < n; ++l) {
            for (int r = l; r < n; r += 2) {
                const string part = s.substr(l, r - l + 1);
                if (equal(part.begin(), part.end(), part.rbegin())) odd.emplace_back(l, r);
            }
        }
        long long best = 0;
        for (const auto& a : odd) {
            for (const auto& b : odd) {
                if (a.second < b.first) best = max(best, 1LL * (a.second - a.first + 1) * (b.second - b.first + 1));
            }
        }
        CHECK_EQ(solve(s), best);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(100000, 'a')), 49999LL * 50001); }), 50);
    return test::finish("1960");
}
