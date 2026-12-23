#include "concurrency.h"

#include "../../C++/1226-the-dining-philosophers.cpp"

static void check(int meals) {
    DiningPhilosophers table;
    // Plain ints on purpose: only the solution's locks may order access to each fork.
    array<int, 5> holder;
    holder.fill(-1);
    array<int, 5> eaten{};
    atomic<int> violations{0};
    vector<function<void()>> bodies;
    for (int id = 0; id < 5; ++id) {
        bodies.push_back([&, id] {
            const int left = id, right = (id + 1) % 5;
            const auto pick = [&, id](int fork) {
                if (holder[fork] != -1) ++violations;
                holder[fork] = id;
            };
            const auto put = [&, id](int fork) {
                if (holder[fork] != id) ++violations;
                holder[fork] = -1;
            };
            for (int meal = 0; meal < meals; ++meal) {
                table.wantsToEat(
                    id, [&] { pick(left); }, [&] { pick(right); },
                    [&] {
                        if (holder[left] != id || holder[right] != id) ++violations;
                        ++eaten[id];
                    },
                    [&] { put(left); }, [&] { put(right); });
            }
        });
    }
    test::run_threads(std::move(bodies));
    CHECK_EQ(violations.load(), 0);
    for (int count : eaten) CHECK_EQ(count, meals);
}

int main() {
    test::watchdog(120);
    check(1);
    for (int round = 0; round < 200; ++round) check(test::rand_int(1, 60));
    for (int round = 0; round < 3; ++round) check(5000);
    return test::finish("1226");
}
