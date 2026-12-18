#include "test_util.h"
#include "../../C++/0134-gas-station.cpp"

static int brute(const vector<int>& gas, const vector<int>& cost) {
    const int n = gas.size();
    for (int s = 0; s < n; ++s) {
        int tank = 0;
        bool ok = true;
        for (int k = 0; k < n && ok; ++k) {
            const int i = (s + k) % n;
            tank += gas[i] - cost[i];
            ok = tank >= 0;
        }
        if (ok) return s;
    }
    return -1;
}

int main() {
    {
        vector<int> g = {1, 2, 3, 4, 5}, c = {3, 4, 5, 1, 2};
        CHECK_EQ(Solution().canCompleteCircuit(g, c), 3);
    }
    {
        vector<int> g = {2, 3, 4}, c = {3, 4, 3};
        CHECK_EQ(Solution().canCompleteCircuit(g, c), -1);
    }
    {
        vector<int> g = {5}, c = {5};
        CHECK_EQ(Solution().canCompleteCircuit(g, c), 0);
    }
    {
        vector<int> g = {0}, c = {1};
        CHECK_EQ(Solution().canCompleteCircuit(g, c), -1);
    }

    for (int iter = 0; iter < 20000; ++iter) {
        const int n = test::rand_int(1, 8);
        vector<int> g(n), c(n);
        for (int& x : g) x = test::rand_int(0, 6);
        for (int& x : c) x = test::rand_int(0, 6);
        const int got = Solution().canCompleteCircuit(g, c);
        // The answer is unique when it exists, so the first valid start matches.
        CHECK_EQ(got, brute(g, c));
    }

    const int n = 100000;
    vector<int> g(n), c(n);
    for (int i = 0; i < n; ++i) {
        g[i] = test::rand_int(0, 10000);
        c[i] = test::rand_int(0, 10000);
    }
    long long net = 0;
    for (int i = 0; i < n; ++i) net += g[i] - c[i];
    // Shift the surplus so the circuit is feasible.
    for (int i = 0; net < 0; ++i) {
        const int cut = min<long long>(c[i], -net);
        c[i] -= cut;
        net += cut;
    }
    int out = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 50; ++rep) out = Solution().canCompleteCircuit(g, c);
    });
    CHECK(out >= 0);
    long long tank = 0, low = 0;
    for (int k = 0; k < n; ++k) {
        tank += g[(out + k) % n] - c[(out + k) % n];
        low = min(low, tank);
    }
    CHECK_EQ(low, 0LL);
    CHECK_FAST(ms, 500.0);
    return test::finish("0134");
}
