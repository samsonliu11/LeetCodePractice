#include "test_util.h"

#include "../../C++/1206-design-skiplist.cpp"

static_assert(!is_copy_constructible_v<Skiplist> && !is_copy_assignable_v<Skiplist>);

static void trace(int steps, int maxValue) {
    Skiplist actual;
    multiset<int> expected;
    for (int step = 0; step < steps; ++step) {
        const int value = test::rand_int(0, maxValue);
        switch (test::rand_int(0, 2)) {
            case 0:
                actual.add(value);
                expected.insert(value);
                break;
            case 1: {
                const auto it = expected.find(value);
                CHECK_EQ(actual.erase(value), it != expected.end());
                if (it != expected.end()) expected.erase(it);
                break;
            }
            default:
                CHECK_EQ(actual.search(value), expected.count(value) > 0);
        }
    }
}

int main() {
    Skiplist example;
    CHECK_EQ(example.search(0), false);
    CHECK_EQ(example.erase(0), false);
    example.add(1);
    example.add(2);
    example.add(3);
    CHECK_EQ(example.search(0), false);
    example.add(4);
    CHECK_EQ(example.search(1), true);
    CHECK_EQ(example.erase(0), false);
    CHECK_EQ(example.erase(1), true);
    CHECK_EQ(example.search(1), false);

    for (int round = 0; round < 200; ++round) trace(300, 8);
    trace(50000, 20000);

    const double ms = test::elapsed_ms([] {
        Skiplist sorted;
        for (int value = 0; value <= 20000; ++value) sorted.add(value);
        for (int value = 20000; value >= 0; --value) CHECK(sorted.search(value));
    });
    CHECK_FAST(ms, 1000);
    return test::finish("1206");
}
