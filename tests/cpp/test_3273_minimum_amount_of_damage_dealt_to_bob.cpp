#include "test_util.h"

#include "../../C++/3273-minimum-amount-of-damage-dealt-to-bob.cpp"

static long long solve(int power, vector<int> damage, vector<int> health) {
    return Solution().minDamage(power, damage, health);
}

int main() {
    CHECK_EQ(solve(4, {1, 2, 3, 4}, {4, 5, 6, 8}), 39LL);
    CHECK_EQ(solve(1, {1, 1, 1, 1}, {1, 2, 3, 4}), 20LL);
    CHECK_EQ(solve(8, {40}, {59}), 320LL);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 6), power = test::rand_int(1, 5);
        const auto damage = test::rand_ints(n, 1, 9), health = test::rand_ints(n, 1, 20);
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        long long best = LLONG_MAX;
        do {
            long long time = 0, total = 0;
            for (int i : order) time += (health[i] + power - 1) / power, total += time * damage[i];
            best = min(best, total);
        } while (next_permutation(order.begin(), order.end()));
        CHECK_EQ(solve(power, damage, health), best);
    }
    CHECK_EQ(solve(1, vector<int>(100000, 10000), vector<int>(100000, 10000)), 500005000000000000LL);
    return test::finish("3273");
}
