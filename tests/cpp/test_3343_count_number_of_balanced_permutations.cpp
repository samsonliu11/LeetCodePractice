#include "test_util.h"

#include "../../C++/3343-count-number-of-balanced-permutations.cpp"

static int solve(string num) {
    return Solution().countBalancedPermutations(num);
}

int main() {
    CHECK_EQ(solve("123"), 2);
    CHECK_EQ(solve("112"), 1);
    CHECK_EQ(solve("12345"), 0);
    for (int round = 0; round < 300; ++round) {
        string s = test::rand_string(test::rand_int(2, 8), round % 2 ? "0123" : "0123456789");
        const string given = s;
        sort(s.begin(), s.end());
        int expected = 0;
        do {
            int balance = 0;
            for (size_t i = 0; i < s.size(); ++i) balance += i % 2 ? s[i] - '0' : '0' - s[i];
            expected += balance == 0;
        } while (next_permutation(s.begin(), s.end()));
        CHECK_EQ(solve(given), expected);
    }
    CHECK(solve(string(80, '9')) == 1);
    return test::finish("3343");
}
