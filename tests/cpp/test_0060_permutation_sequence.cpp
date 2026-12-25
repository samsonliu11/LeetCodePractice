#include "test_util.h"

#include "../../C++/0060-permutation-sequence.cpp"

int main() {
    const auto solve = [](int n, int k) { return Solution().getPermutation(n, k); };
    CHECK_EQ(solve(3, 3), string("213"));
    CHECK_EQ(solve(4, 9), string("2314"));
    CHECK_EQ(solve(3, 1), string("123"));
    for (int n = 1; n <= 7; ++n) {
        string expected = string("123456789").substr(0, n);
        int k = 0;
        do {
            CHECK_EQ(solve(n, ++k), expected);
        } while (next_permutation(expected.begin(), expected.end()));
    }
    CHECK_EQ(solve(9, 362880), string("987654321"));
    return test::finish("0060");
}
