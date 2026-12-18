#include "test_util.h"
#include "../../C++/0473-matchsticks-to-square.cpp"

// Tries all 4^n side assignments.
static bool brute(const vector<int>& a) {
    const int n = a.size();
    int total = 1;
    for (int i = 0; i < n; ++i) total *= 4;
    for (int code = 0; code < total; ++code) {
        long long side[4] = {0, 0, 0, 0};
        int c = code;
        for (int i = 0; i < n; ++i, c /= 4) side[c % 4] += a[i];
        if (side[0] == side[1] && side[1] == side[2] && side[2] == side[3]) return true;
    }
    return false;
}

int main() {
    {
        vector<int> a = {1, 1, 2, 2, 2};
        CHECK_EQ(Solution().makesquare(a), true);
    }
    {
        vector<int> a = {3, 3, 3, 3, 4};
        CHECK_EQ(Solution().makesquare(a), false);
    }
    {
        vector<int> a = {5};
        CHECK_EQ(Solution().makesquare(a), false);
    }
    {
        vector<int> a = {100000000, 100000000, 100000000, 100000000};
        CHECK_EQ(Solution().makesquare(a), true);
    }
    {
        vector<int> a = {5, 5, 5, 5, 4, 4, 4, 4, 3, 3, 3, 3};
        CHECK_EQ(Solution().makesquare(a), true);
    }

    for (int iter = 0; iter < 3000; ++iter) {
        vector<int> a(test::rand_int(1, 7));
        for (int& x : a) x = test::rand_int(1, 6);
        CHECK_EQ(Solution().makesquare(a), brute(a));
    }

    vector<int> big(15);
    for (int i = 0; i < 15; ++i) big[i] = 1 + i;
    big[14] = 1;
    bool out = true;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 10; ++rep) out = Solution().makesquare(big);
    });
    CHECK_EQ(out, false);
    CHECK_FAST(ms, 1500.0);
    return test::finish("0473");
}
