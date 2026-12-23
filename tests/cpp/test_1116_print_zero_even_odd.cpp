#include "concurrency.h"

#include "../../C++/1116-print-zero-even-odd.cpp"

static void check(int n) {
    ZeroEvenOdd printer(n);
    string output;
    const auto print = [&](int x) { output += to_string(x); };
    test::run_threads({[&] { printer.zero(print); }, [&] { printer.even(print); },
                       [&] { printer.odd(print); }});
    string expected;
    for (int i = 1; i <= n; ++i) expected += "0" + to_string(i);
    CHECK_EQ(output, expected);
}

int main() {
    test::watchdog(120);
    check(1);
    check(2);
    check(5);
    for (int round = 0; round < 200; ++round) check(test::rand_int(1, 30));
    for (int round = 0; round < 5; ++round) check(1000);
    return test::finish("1116");
}
