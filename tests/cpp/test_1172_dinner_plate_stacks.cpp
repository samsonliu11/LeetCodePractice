#include "test_util.h"

#include "../../C++/1172-dinner-plate-stacks.cpp"

struct Naive {
    size_t capacity;
    vector<vector<int>> stacks = vector<vector<int>>(200);

    void push(int val) {
        size_t i = 0;
        while (stacks[i].size() == capacity) ++i;
        stacks[i].push_back(val);
    }
    int take(int i) {
        if (i < 0 || stacks[i].empty()) return -1;
        const int val = stacks[i].back();
        stacks[i].pop_back();
        return val;
    }
    int pop() {
        int i = static_cast<int>(stacks.size()) - 1;
        while (i >= 0 && stacks[i].empty()) --i;
        return take(i);
    }
};

int main() {
    {
        DinnerPlates plates(2);
        for (int val = 1; val <= 5; ++val) plates.push(val);
        CHECK_EQ(plates.popAtStack(0), 2);
        plates.push(20);
        plates.push(21);
        CHECK_EQ(plates.popAtStack(0), 20);
        CHECK_EQ(plates.popAtStack(2), 21);
        for (int expected : {5, 4, 3, 1, -1}) CHECK_EQ(plates.pop(), expected);
    }
    for (int round = 0; round < 300; ++round) {
        const int capacity = test::rand_int(1, 3), pushes = test::rand_int(1, 3);
        DinnerPlates plates(capacity);
        Naive naive{static_cast<size_t>(capacity)};
        for (int step = 0; step < 100; ++step) {
            const int kind = test::rand_int(0, 4);
            if (kind <= pushes) {
                plates.push(step + 1);
                naive.push(step + 1);
            } else if (kind == 4) {
                CHECK_EQ(plates.pop(), naive.pop());
            } else {
                const int index = test::rand_int(0, 20);
                CHECK_EQ(plates.popAtStack(index), naive.take(index));
            }
        }
    }
    CHECK_FAST(test::elapsed_ms([&] {
        DinnerPlates plates(1);
        for (int i = 0; i < 100000; ++i) plates.push(i % 20000 + 1);
        for (int i = 0; i < 99999; ++i) plates.popAtStack(i);
        CHECK_EQ(plates.pop(), 20000);
        CHECK_EQ(plates.pop(), -1);
    }), 300);
    return test::finish("1172");
}
