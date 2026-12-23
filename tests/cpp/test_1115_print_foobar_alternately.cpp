#include "concurrency.h"

#include "../../C++/1115-print-foobar-alternately.cpp"

static void check(int n) {
    FooBar printer(n);
    // Unsynchronized on purpose: ThreadSanitizer then checks the solution's own ordering.
    string output;
    test::run_threads({[&] { printer.foo([&] { output += "foo"; }); },
                       [&] { printer.bar([&] { output += "bar"; }); }});
    string expected;
    for (int i = 0; i < n; ++i) expected += "foobar";
    CHECK_EQ(output, expected);
}

int main() {
    test::watchdog(120);
    check(1);
    check(2);
    for (int round = 0; round < 200; ++round) check(test::rand_int(1, 30));
    for (int round = 0; round < 5; ++round) check(1000);
    return test::finish("1115");
}
