#include "test_util.h"

#include "../../C++/2167-minimum-time-to-remove-all-cars-containing-illegal-goods.cpp"

static int brute(const string& s) {
    const int n = s.size();
    int best = n;
    for (int left = 0; left <= n; ++left) {
        for (int right = left; right <= n; ++right) {
            const int inside = static_cast<int>(count(s.begin() + left, s.begin() + right, '1'));
            best = min(best, left + n - right + 2 * inside);
        }
    }
    return best;
}

int main() {
    const auto solve = [](string s) { return Solution().minimumTime(s); };
    CHECK_EQ(solve("1100101"), 5);
    CHECK_EQ(solve("0010"), 2);
    for (int round = 0; round < 2000; ++round) {
        const auto cars = test::rand_string(test::rand_int(1, 16), round % 2 ? "01" : "0001");
        CHECK_EQ(solve(cars), brute(cars));
    }
    CHECK_EQ(solve(string(200000, '1')), 200000);
    CHECK_EQ(solve(string(200000, '0')), 0);
    return test::finish("2167");
}
