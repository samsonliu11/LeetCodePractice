#include "test_util.h"

#include "../../C++/1012-numbers-with-repeated-digits.cpp"

int main() {
    const auto solve = [](int n) { return Solution().numDupDigitsAtMostN(n); };
    CHECK_EQ(solve(20), 1);
    CHECK_EQ(solve(100), 10);
    CHECK_EQ(solve(1000), 262);
    int expected = 0;
    for (int n = 1; n <= 20000; ++n) {
        const string digits = to_string(n);
        expected += set<char>(digits.begin(), digits.end()).size() < digits.size();
        CHECK_EQ(solve(n), expected);
    }
    CHECK_EQ(solve(1000000000), 994388230);
    CHECK_EQ(solve(999999999), 994388229);
    return test::finish("1012");
}
