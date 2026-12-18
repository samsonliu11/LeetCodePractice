#include "test_util.h"
#include "../../C++/0335-self-crossing.cpp"

// Checks every pair of non-adjacent axis-aligned segments for a shared point.
static bool brute(const vector<int>& d) {
    vector<array<long long, 4>> seg;
    long long x = 0, y = 0;
    const int dx[4] = {0, -1, 0, 1}, dy[4] = {1, 0, -1, 0};
    for (size_t i = 0; i < d.size(); ++i) {
        const long long nx = x + dx[i % 4] * d[i], ny = y + dy[i % 4] * d[i];
        seg.push_back({min(x, nx), min(y, ny), max(x, nx), max(y, ny)});
        x = nx, y = ny;
    }
    for (size_t i = 0; i < seg.size(); ++i)
        for (size_t j = i + 2; j < seg.size(); ++j) {
            const auto& a = seg[i];
            const auto& b = seg[j];
            if (a[0] <= b[2] && b[0] <= a[2] && a[1] <= b[3] && b[1] <= a[3]) return true;
        }
    return false;
}

int main() {
    {
        vector<int> d = {2, 1, 1, 2};
        CHECK_EQ(Solution().isSelfCrossing(d), true);
    }
    {
        vector<int> d = {1, 2, 3, 4};
        CHECK_EQ(Solution().isSelfCrossing(d), false);
    }
    {
        vector<int> d = {1, 1, 1, 2, 1};
        CHECK_EQ(Solution().isSelfCrossing(d), true);
    }
    {
        vector<int> d = {1, 1, 2, 2, 1, 1};
        CHECK_EQ(Solution().isSelfCrossing(d), true);
    }
    {
        vector<int> d = {5};
        CHECK_EQ(Solution().isSelfCrossing(d), false);
    }
    {
        vector<int> d = {3, 3, 4, 2, 2};
        CHECK_EQ(Solution().isSelfCrossing(d), false);
    }

    for (int iter = 0; iter < 30000; ++iter) {
        vector<int> d(test::rand_int(1, 10));
        for (int& v : d) v = test::rand_int(1, 5);
        CHECK_EQ(Solution().isSelfCrossing(d), brute(d));
    }

    vector<int> spiral(100000);
    for (int i = 0; i < 100000; ++i) spiral[i] = i + 1;
    vector<int> inward(100000);
    for (int i = 0; i < 100000; ++i) inward[i] = 100000 - i;
    bool a = true, b = false;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 50; ++rep) {
            a = Solution().isSelfCrossing(spiral);
            b = Solution().isSelfCrossing(inward);
        }
    });
    CHECK_EQ(a, false);
    CHECK_EQ(b, false);
    CHECK_FAST(ms, 1000.0);
    return test::finish("0335");
}
