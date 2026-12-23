#include "test_util.h"

#include "../../C++/0307-range-sum-query-mutable.cpp"

int main() {
    vector<int> sample{1, 3, 5};
    NumArray example(sample);
    CHECK_EQ(example.sumRange(0, 2), 9);
    example.update(1, 2);
    CHECK_EQ(example.sumRange(0, 2), 8);

    for (int round = 0; round < 200; ++round) {
        const int n = test::rand_int(1, 20);
        vector<int> values(n);
        for (int& value : values) value = test::rand_int(-100, 100);
        NumArray actual(values);
        for (int step = 0; step < 100; ++step) {
            int left = test::rand_int(0, n - 1), right = test::rand_int(0, n - 1);
            if (test::rand_int(0, 1)) {
                values[left] = test::rand_int(-100, 100);
                actual.update(left, values[left]);
            } else {
                if (left > right) swap(left, right);
                CHECK_EQ(actual.sumRange(left, right),
                         accumulate(values.begin() + left, values.begin() + right + 1, 0));
            }
        }
    }

    vector<int> large(30000, 100);
    const double ms = test::elapsed_ms([&] {
        NumArray actual(large);
        for (int i = 0; i < 15000; ++i) {
            actual.update(i, -100);
            CHECK_EQ(actual.sumRange(0, 29999), 3000000 - 200 * (i + 1));
        }
    });
    CHECK_FAST(ms, 500);
    return test::finish("0307");
}
