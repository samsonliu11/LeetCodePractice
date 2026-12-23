#include "concurrency.h"

#include "../../C++/1117-building-h2o.cpp"

static void check(const string& water) {
    H2O builder;
    string output;
    vector<function<void()>> bodies;
    for (char atom : water) {
        if (atom == 'H') {
            bodies.push_back([&] { builder.hydrogen([&] { output += 'H'; }); });
        } else {
            bodies.push_back([&] { builder.oxygen([&] { output += 'O'; }); });
        }
    }
    test::run_threads(std::move(bodies));
    CHECK_EQ(output.size() == water.size(), true);
    for (size_t i = 0; i + 3 <= output.size(); i += 3) {
        CHECK_EQ(static_cast<int>(count(output.begin() + i, output.begin() + i + 3, 'H')), 2);
    }
}

// No atom may pass until a complete molecule has arrived.
static void check_barrier(bool oxygenLast) {
    H2O builder;
    atomic<int> released{0};
    const auto release = [&] { ++released; };
    vector<thread> early;
    early.emplace_back([&] { builder.hydrogen(release); });
    early.emplace_back([&, oxygenLast] {
        if (oxygenLast) builder.hydrogen(release);
        else builder.oxygen(release);
    });
    this_thread::sleep_for(chrono::milliseconds(5));
    CHECK_EQ(released.load(), 0);
    if (oxygenLast) builder.oxygen(release);
    else builder.hydrogen(release);
    for (thread& worker : early) worker.join();
    CHECK_EQ(released.load(), 3);
}

int main() {
    test::watchdog(120);
    check("HOH");
    check("OOHHHH");
    for (int round = 0; round < 10; ++round) check_barrier(round % 2 == 0);
    for (int round = 0; round < 150; ++round) {
        const int n = round < 10 ? 20 : test::rand_int(1, 8);
        string water = string(2 * n, 'H') + string(n, 'O');
        shuffle(water.begin(), water.end(), test::rng());
        check(water);
    }
    return test::finish("1117");
}
