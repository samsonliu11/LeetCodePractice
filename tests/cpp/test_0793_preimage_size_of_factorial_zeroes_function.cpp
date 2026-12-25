#include "test_util.h"

#include "../../C++/0793-preimage-size-of-factorial-zeroes-function.cpp"

int main() {
    const auto solve = [](int k) { return Solution().preimageSizeFZF(k); };
    CHECK_EQ(solve(0), 5);
    CHECK_EQ(solve(5), 0);
    CHECK_EQ(solve(3), 5);
    map<int, int> expected;
    for (int x = 0, count = 0; x <= 20000; ++x) {
        for (int rest = x; rest > 0 && rest % 5 == 0; rest /= 5) ++count;
        ++expected[count];
    }
    for (int k = 0; k <= 4900; ++k) CHECK_EQ(solve(k), expected[k]);
    CHECK_EQ(solve(1000000000), 5);
    return test::finish("0793");
}
