#include "test_util.h"

#include "../../C++/0878-nth-magical-number.cpp"

int main() {
    const auto solve = [](int n, int a, int b) { return Solution().nthMagicalNumber(n, a, b); };
    CHECK_EQ(solve(1, 2, 3), 2);
    CHECK_EQ(solve(4, 2, 3), 6);
    CHECK_EQ(solve(5, 2, 4), 10);
    CHECK_EQ(solve(1000000000, 40000, 40000), 999720007);
    for (int a = 2; a <= 14; ++a)
        for (int b = 2; b <= 14; ++b)
            for (int value = 1, rank = 0; rank < 60; ++value)
                if (value % a == 0 || value % b == 0) CHECK_EQ(solve(++rank, a, b), value);
    for (int round = 0; round < 40; ++round) {
        // Values past the modulus, enumerated by merging the two multiple sequences.
        const int a = test::rand_int(20000, 40000), b = test::rand_int(20000, 40000), n = test::rand_int(100000, 200000);
        long long x = a, y = b, value = 0;
        for (int i = 0; i < n; ++i) {
            value = min(x, y);
            if (x == value) x += a;
            if (y == value) y += b;
        }
        CHECK_EQ(solve(n, a, b), static_cast<int>(value % 1000000007));
    }
    return test::finish("0878");
}
