#include "test_util.h"

#include "../../C++/2953-count-complete-substrings.cpp"

static int solve(string word, int k) {
    return Solution().countCompleteSubstrings(word, k);
}

int main() {
    CHECK_EQ(solve("igigee", 2), 3);
    CHECK_EQ(solve("aaabbbccc", 3), 6);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 14), k = test::rand_int(1, 4);
        const string word = test::rand_string(n, "abcde");
        int expected = 0;
        for (int l = 0; l < n; ++l) {
            map<char, int> count;
            for (int r = l; r < n && (r == l || abs(word[r] - word[r - 1]) <= 2); ++r) {
                ++count[word[r]];
                expected += all_of(count.begin(), count.end(), [&](const auto& item) { return item.second == k; });
            }
        }
        CHECK_EQ(solve(word, k), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(100000, 'a'), 1), 100000); }), 100);
    return test::finish("2953");
}
