#include "test_util.h"

#include "../../C++/0004-median-of-two-sorted-arrays.cpp"

static double brute(vector<int> a, const vector<int>& b) {
    a.insert(a.end(), b.begin(), b.end());
    sort(a.begin(), a.end());
    return (a[(a.size() - 1) / 2] + a[a.size() / 2]) / 2.0;
}

static vector<int> random_sorted(int size, int limit) {
    vector<int> values(size);
    for (int& value : values) value = test::rand_int(-limit, limit);
    sort(values.begin(), values.end());
    return values;
}

int main() {
    const auto solve = [](vector<int> a, vector<int> b) { return Solution().findMedianSortedArrays(a, b); };
    CHECK(solve({1, 3}, {2}) == 2.0);
    CHECK(solve({1, 2}, {3, 4}) == 2.5);
    CHECK(solve({}, {1}) == 1.0);
    CHECK(solve({-1000000}, {1000000}) == 0.0);
    for (int round = 0; round < 20000; ++round) {
        const int m = test::rand_int(0, 8), n = test::rand_int(m == 0 ? 1 : 0, 8);
        const vector<int> a = random_sorted(m, round % 2 ? 4 : 1000000);
        const vector<int> b = random_sorted(n, round % 2 ? 4 : 1000000);
        CHECK(solve(a, b) == brute(a, b));
    }
    for (int m : {0, 1, 999, 1000}) {
        const vector<int> a = random_sorted(m, 1000000), b = random_sorted(1000, 1000000);
        CHECK(solve(a, b) == brute(a, b));
        CHECK(solve(b, a) == brute(a, b));
    }
    return test::finish("0004");
}
