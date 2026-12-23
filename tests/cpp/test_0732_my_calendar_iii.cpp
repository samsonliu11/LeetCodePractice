#include "test_util.h"

#include "../../C++/0732-my-calendar-iii.cpp"

int main() {
    MyCalendarThree example;
    const vector<array<int, 3>> calls{{10, 20, 1}, {50, 60, 1}, {10, 40, 2}, {5, 15, 3}, {5, 10, 3}, {25, 55, 3}};
    for (const auto& [start, end, expected] : calls) CHECK_EQ(example.book(start, end), expected);

    for (int round = 0; round < 500; ++round) {
        MyCalendarThree actual;
        array<int, 30> cells{};
        for (int step = 0; step < 30; ++step) {
            const int start = test::rand_int(0, 28), end = test::rand_int(start + 1, 29);
            for (int x = start; x < end; ++x) ++cells[x];
            CHECK_EQ(actual.book(start, end), *max_element(cells.begin(), cells.end()));
        }
    }

    MyCalendarThree nested, disjoint;
    for (int i = 0; i < 400; ++i) {
        CHECK_EQ(nested.book(i, 1000000000 - i), i + 1);
        CHECK_EQ(disjoint.book(i, i + 1), 1);
    }
    return test::finish("0732");
}
