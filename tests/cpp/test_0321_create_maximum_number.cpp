#include "test_util.h"
#include "../../C++/0321-create-maximum-number.cpp"

// Exhaustive DP over (i, j, remaining) choosing the lexicographically largest sequence.
static vector<int> brute(const vector<int>& a, const vector<int>& b, int k) {
    const int m = a.size(), n = b.size();
    map<tuple<int, int, int>, vector<int>> memo;
    function<vector<int>(int, int, int)> go = [&](int i, int j, int r) -> vector<int> {
        if (r == 0) return {};
        if ((m - i) + (n - j) < r) return {-1};
        auto key = make_tuple(i, j, r);
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;
        vector<int> best = {-1};
        for (int x = i; x < m; ++x) {
            vector<int> rest = go(x + 1, j, r - 1);
            if (!rest.empty() && rest[0] == -1) continue;
            rest.insert(rest.begin(), a[x]);
            if (best[0] == -1 || rest > best) best = rest;
        }
        for (int y = j; y < n; ++y) {
            vector<int> rest = go(i, y + 1, r - 1);
            if (!rest.empty() && rest[0] == -1) continue;
            rest.insert(rest.begin(), b[y]);
            if (best[0] == -1 || rest > best) best = rest;
        }
        return memo[key] = best;
    };
    return go(0, 0, k);
}

int main() {
    {
        vector<int> a = {3, 4, 6, 5}, b = {9, 1, 2, 5, 8, 3};
        CHECK_EQ(Solution().maxNumber(a, b, 5), (vector<int>{9, 8, 6, 5, 3}));
    }
    {
        vector<int> a = {6, 7}, b = {6, 0, 4};
        CHECK_EQ(Solution().maxNumber(a, b, 5), (vector<int>{6, 7, 6, 0, 4}));
    }
    {
        vector<int> a = {3, 9}, b = {8, 9};
        CHECK_EQ(Solution().maxNumber(a, b, 3), (vector<int>{9, 8, 9}));
    }
    {
        vector<int> a = {2, 5, 6, 4, 4, 0}, b = {7, 3, 8, 0, 6, 5, 7, 6, 2};
        CHECK_EQ(Solution().maxNumber(a, b, 15),
                 (vector<int>{7, 3, 8, 2, 5, 6, 4, 4, 0, 6, 5, 7, 6, 2, 0}));
    }
    {
        vector<int> a = {0}, b = {0};
        CHECK_EQ(Solution().maxNumber(a, b, 1), (vector<int>{0}));
    }

    for (int iter = 0; iter < 1500; ++iter) {
        vector<int> a(test::rand_int(1, 5)), b(test::rand_int(1, 5));
        for (int& x : a) x = test::rand_int(0, 3);
        for (int& x : b) x = test::rand_int(0, 3);
        const int k = test::rand_int(1, a.size() + b.size());
        CHECK_EQ(Solution().maxNumber(a, b, k), brute(a, b, k));
    }

    vector<int> a(500), b(500);
    for (int& x : a) x = test::rand_int(0, 9);
    for (int& x : b) x = test::rand_int(0, 9);
    vector<int> out;
    const double ms = test::elapsed_ms([&] { out = Solution().maxNumber(a, b, 500); });
    CHECK_EQ((int)out.size(), 500);
    CHECK_FAST(ms, 3000.0);
    return test::finish("0321");
}
