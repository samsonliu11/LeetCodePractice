#include "test_util.h"

#include "../../C++/3855-sum-of-k-digit-numbers-in-a-range.cpp"

static int solve(int l, int r, int k) {
    return Solution().sumOfNumbers(l, r, k);
}

int main() {
    CHECK_EQ(solve(1, 2, 2), 66);
    CHECK_EQ(solve(0, 1, 3), 444);
    CHECK_EQ(solve(5, 5, 10), 555555520);
    for (int l = 0; l <= 9; ++l) {
        for (int r = l; r <= 9; ++r) {
            for (int k = 1, size = 10; k <= 4; ++k, size *= 10) {
                long long expected = 0;
                for (int x = 0; x < size; ++x) {
                    bool good = true;
                    for (int i = 0, y = x; i < k; ++i, y /= 10) good = good && l <= y % 10 && y % 10 <= r;
                    if (good) expected += x;
                }
                CHECK_EQ(solve(l, r, k), static_cast<int>(expected));
            }
        }
    }
    return test::finish("3855");
}
