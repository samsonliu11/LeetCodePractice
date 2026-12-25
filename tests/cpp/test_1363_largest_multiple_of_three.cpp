#include "test_util.h"

#include "../../C++/1363-largest-multiple-of-three.cpp"

static string brute(vector<int> digits) {
    sort(digits.rbegin(), digits.rend());
    string best;
    for (int mask = 1; mask < 1 << digits.size(); ++mask) {
        string number;
        int sum = 0;
        for (size_t i = 0; i < digits.size(); ++i) {
            if (mask >> i & 1) {
                number += static_cast<char>('0' + digits[i]);
                sum += digits[i];
            }
        }
        if (sum % 3 != 0) continue;
        if (number[0] == '0') number = "0";
        if (number.size() > best.size() || (number.size() == best.size() && number > best)) best = number;
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> digits) { return Solution().largestMultipleOfThree(digits); };
    CHECK_EQ(solve({8, 1, 9}), string("981"));
    CHECK_EQ(solve({8, 6, 7, 1, 0}), string("8760"));
    CHECK_EQ(solve({1}), string(""));
    for (int round = 0; round < 3000; ++round) {
        const auto digits = test::rand_ints(test::rand_int(1, 8), 0, round % 3 ? 9 : 2);
        CHECK_EQ(solve(digits), brute(digits));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(10000, 8)), string(9999, '8'));
        CHECK_EQ(solve(vector<int>(10000, 0)), "0");
    }), 20);
    return test::finish("1363");
}
