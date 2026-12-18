#include "test_util.h"
#include "../../C++/2080-range-frequency-queries.cpp"

int main() {
    {
        vector<int> arr = {12, 33, 4, 56, 22, 2, 34, 33, 22, 12, 34, 56};
        RangeFreqQuery q(arr);
        CHECK_EQ(q.query(1, 2, 4), 1);
        CHECK_EQ(q.query(0, 11, 33), 2);
        CHECK_EQ(q.query(0, 11, 99), 0);
        CHECK_EQ(q.query(3, 3, 56), 1);
        CHECK_EQ(q.query(4, 4, 56), 0);
    }
    {
        vector<int> arr = {7};
        RangeFreqQuery q(arr);
        CHECK_EQ(q.query(0, 0, 7), 1);
        CHECK_EQ(q.query(0, 0, 1), 0);
    }

    for (int iter = 0; iter < 300; ++iter) {
        vector<int> arr(test::rand_int(1, 30));
        for (int& x : arr) x = test::rand_int(1, 5);
        RangeFreqQuery q(arr);
        for (int t = 0; t < 30; ++t) {
            int l = test::rand_int(0, arr.size() - 1), r = test::rand_int(0, arr.size() - 1);
            if (l > r) swap(l, r);
            const int v = test::rand_int(1, 6);
            CHECK_EQ(q.query(l, r, v), (int)count(arr.begin() + l, arr.begin() + r + 1, v));
        }
    }

    const int n = 100000;
    vector<int> arr(n);
    for (int& x : arr) x = test::rand_int(1, 3);
    long long sum = 0;
    const double ms = test::elapsed_ms([&] {
        RangeFreqQuery q(arr);
        for (int t = 0; t < 100000; ++t) sum += q.query(0, n - 1, 1 + t % 3);
    });
    CHECK_EQ(sum, 100000LL / 3 * n + (100000 % 3 >= 1 ? (long long)count(arr.begin(), arr.end(), 1) : 0));
    CHECK_FAST(ms, 1000.0);
    return test::finish("2080");
}
