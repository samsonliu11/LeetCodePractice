#include "test_util.h"

#include "../../C++/0895-maximum-frequency-stack.cpp"

static int reference_pop(vector<int>& stack) {
    map<int, int> counts;
    int most = 0;
    for (int value : stack) most = max(most, ++counts[value]);
    for (size_t i = stack.size(); i-- > 0;) {
        if (counts[stack[i]] != most) continue;
        const int value = stack[i];
        stack.erase(stack.begin() + i);
        return value;
    }
    return -1;
}

int main() {
    FreqStack example;
    for (int value : {5, 7, 5, 7, 4, 5}) example.push(value);
    for (int expected : {5, 7, 5, 4}) CHECK_EQ(example.pop(), expected);

    for (int round = 0; round < 200; ++round) {
        FreqStack actual;
        vector<int> expected;
        for (int step = 0; step < 200; ++step) {
            if (expected.empty() || test::rand_int(0, 2)) {
                const int value = test::rand_int(0, 5) * 200000000;
                actual.push(value);
                expected.push_back(value);
            } else {
                CHECK_EQ(actual.pop(), reference_pop(expected));
            }
        }
        while (!expected.empty()) CHECK_EQ(actual.pop(), reference_pop(expected));
    }

    const double ms = test::elapsed_ms([] {
        FreqStack large;
        for (int i = 0; i < 10000; ++i) large.push(1000000000);
        for (int i = 0; i < 10000; ++i) CHECK_EQ(large.pop(), 1000000000);
    });
    CHECK_FAST(ms, 1000);
    return test::finish("0895");
}
