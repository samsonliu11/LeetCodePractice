#include "test_util.h"
#include "../../C++/0307-range-sum-query-mutable.cpp"

int main() {
    {
        vector<int> nums = {1, 3, 5};
        NumArray obj(nums);
        CHECK_EQ(obj.sumRange(0, 2), 9);
        obj.update(1, 2);
        CHECK_EQ(obj.sumRange(0, 2), 8);
    }
    {
        vector<int> nums = {-100};
        NumArray obj(nums);
        CHECK_EQ(obj.sumRange(0, 0), -100);
        obj.update(0, 100);
        CHECK_EQ(obj.sumRange(0, 0), 100);
        obj.update(0, 100);
        CHECK_EQ(obj.sumRange(0, 0), 100);
    }

    for (int iter = 0; iter < 500; ++iter) {
        const int n = test::rand_int(1, 40);
        vector<int> values(n);
        for (int& x : values) x = test::rand_int(-100, 100);
        vector<int> copy = values;
        NumArray obj(copy);
        for (int op = 0; op < 60; ++op) {
            if (test::rand_int(0, 4) < 2) {
                const int i = test::rand_int(0, n - 1), v = test::rand_int(-100, 100);
                obj.update(i, v);
                values[i] = v;
            } else {
                const int l = test::rand_int(0, n - 1), r = test::rand_int(l, n - 1);
                CHECK_EQ(obj.sumRange(l, r), accumulate(values.begin() + l, values.begin() + r + 1, 0));
            }
        }
    }

    const int n = 30000;
    vector<int> values(n);
    for (int& x : values) x = test::rand_int(-100, 100);
    vector<int> copy = values;
    long long checksum = 0;
    const double ms = test::elapsed_ms([&] {
        NumArray obj(copy);
        for (int op = 0; op < 30000; ++op) {
            if (op % 2) {
                const int i = test::rand_int(0, n - 1), v = test::rand_int(-100, 100);
                obj.update(i, v);
                values[i] = v;
            } else {
                checksum += obj.sumRange(0, n - 1);
            }
        }
        CHECK_EQ(obj.sumRange(0, n - 1), accumulate(values.begin(), values.end(), 0));
    });
    CHECK(checksum != LLONG_MIN);
    CHECK_FAST(ms, 2000);

    return test::finish("0307");
}
