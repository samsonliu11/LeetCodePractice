#include "test_util.h"

#include "../../C++/0715-range-module.cpp"

int main() {
    RangeModule example;
    example.addRange(10, 20);
    example.removeRange(14, 16);
    CHECK_EQ(example.queryRange(10, 14), true);
    CHECK_EQ(example.queryRange(13, 15), false);
    CHECK_EQ(example.queryRange(16, 17), true);
    CHECK_EQ(example.queryRange(20, 21), false);

    // Tracks each unit cell [x, x + 1) of a small domain.
    for (int round = 0; round < 500; ++round) {
        RangeModule actual;
        array<bool, 21> tracked{};
        for (int step = 0; step < 100; ++step) {
            const int left = test::rand_int(1, 19), right = test::rand_int(left + 1, 20);
            const auto begin = tracked.begin() + left, end = tracked.begin() + right;
            const int kind = test::rand_int(0, 2);
            if (kind == 0) {
                actual.addRange(left, right);
                fill(begin, end, true);
            } else if (kind == 1) {
                actual.removeRange(left, right);
                fill(begin, end, false);
            }
            CHECK_EQ(actual.queryRange(left, right), all_of(begin, end, [](bool cell) { return cell; }));
            for (int x = 1; x < 20; ++x) CHECK_EQ(actual.queryRange(x, x + 1), static_cast<bool>(tracked[x]));
        }
    }

    RangeModule large;
    const double ms = test::elapsed_ms([&] {
        for (int i = 0; i < 4999; ++i) large.addRange(1 + 4 * i, 3 + 4 * i);
        CHECK_EQ(large.queryRange(1, 5), false);
        large.addRange(1, 1000000000);
        CHECK_EQ(large.queryRange(1, 1000000000), true);
        for (int i = 0; i < 4999; ++i) large.removeRange(1 + 4 * i, 3 + 4 * i);
        CHECK_EQ(large.queryRange(3, 5), true);
        CHECK_EQ(large.queryRange(3, 6), false);
    });
    CHECK_FAST(ms, 500);
    return test::finish("0715");
}
