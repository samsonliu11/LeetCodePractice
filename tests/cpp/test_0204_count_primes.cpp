#include "test_util.h"
#include "../../C++/0204-count-primes.cpp"

static int brute(int n) {
    int count = 0;
    for (int x = 2; x < n; ++x) {
        bool prime = true;
        for (int d = 2; d * d <= x; ++d)
            if (x % d == 0) {
                prime = false;
                break;
            }
        count += prime;
    }
    return count;
}

int main() {
    CHECK_EQ(Solution().countPrimes(10), 4);
    CHECK_EQ(Solution().countPrimes(0), 0);
    CHECK_EQ(Solution().countPrimes(1), 0);

    CHECK_EQ(Solution().countPrimes(2), 0);
    CHECK_EQ(Solution().countPrimes(3), 1);
    CHECK_EQ(Solution().countPrimes(4), 2);
    CHECK_EQ(Solution().countPrimes(100), 25);

    for (int n = 0; n <= 3000; ++n) CHECK_EQ(Solution().countPrimes(n), brute(n));
    for (int iter = 0; iter < 50; ++iter) {
        const int n = test::rand_int(3000, 100000);
        CHECK_EQ(Solution().countPrimes(n), brute(n));
    }

    int got = 0;
    const double ms = test::elapsed_ms([&] { got = Solution().countPrimes(5000000); });
    CHECK_EQ(got, 348513);
    CHECK_FAST(ms, 2000);

    return test::finish("0204");
}
