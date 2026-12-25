#include "test_util.h"

#include "../../C++/0902-numbers-at-most-n-given-digit-set.cpp"

int main() {
    const auto solve = [](vector<string> digits, int n) {
        return Solution().atMostNGivenDigitSet(digits, n);
    };
    CHECK_EQ(solve({"1", "3", "5", "7"}, 100), 20);
    CHECK_EQ(solve({"1", "4", "9"}, 1000000000), 29523);
    CHECK_EQ(solve({"7"}, 8), 1);
    for (int round = 0; round < 300; ++round) {
        vector<string> digits;
        for (char digit = '1'; digit <= '9'; ++digit) {
            if (test::rand_int(0, 2) == 0) digits.push_back(string(1, digit));
        }
        if (digits.empty()) digits.push_back("7");
        string allowed;
        for (const auto& digit : digits) allowed += digit;
        const int n = test::rand_int(1, 3000);
        int expected = 0;
        for (int x = 1; x <= n; ++x) expected += to_string(x).find_first_not_of(allowed) == string::npos;
        CHECK_EQ(solve(digits, n), expected);
    }
    int all = 0;
    for (int length = 1, power = 9; length <= 9; ++length, power *= length <= 9 ? 9 : 1) all += power;
    CHECK_EQ(solve({"1", "2", "3", "4", "5", "6", "7", "8", "9"}, 1000000000), all);
    return test::finish("0902");
}
