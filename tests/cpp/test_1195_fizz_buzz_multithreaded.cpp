#include "concurrency.h"

#include "../../C++/1195-fizz-buzz-multithreaded.cpp"

static void check(int n) {
    FizzBuzz printer(n);
    vector<string> output;
    test::run_threads({[&] { printer.fizz([&] { output.push_back("fizz"); }); },
                       [&] { printer.buzz([&] { output.push_back("buzz"); }); },
                       [&] { printer.fizzbuzz([&] { output.push_back("fizzbuzz"); }); },
                       [&] { printer.number([&](int x) { output.push_back(to_string(x)); }); }});
    vector<string> expected;
    for (int i = 1; i <= n; ++i) {
        string word = string(i % 3 ? "" : "fizz") + (i % 5 ? "" : "buzz");
        expected.push_back(word.empty() ? to_string(i) : word);
    }
    CHECK_EQ(output, expected);
}

int main() {
    test::watchdog(120);
    for (int round = 0; round < 10; ++round) {
        for (int n = 1; n <= 50; ++n) check(n);
    }
    return test::finish("1195");
}
