#include "test_util.h"

#include "../../C++/1606-find-servers-that-handled-most-number-of-requests.cpp"

static vector<int> brute(int k, const vector<int>& arrival, const vector<int>& load) {
    vector<long long> free_at(k);
    vector<int> handled(k), busiest;
    for (size_t i = 0; i < arrival.size(); ++i) {
        for (int step = 0; step < k; ++step) {
            const int server = (i + step) % k;
            if (free_at[server] > arrival[i]) continue;
            free_at[server] = static_cast<long long>(arrival[i]) + load[i];
            ++handled[server];
            break;
        }
    }
    for (int server = 0; server < k; ++server) {
        if (handled[server] == *max_element(handled.begin(), handled.end())) busiest.push_back(server);
    }
    return busiest;
}

static vector<int> random_arrivals(int n, int gap) {
    vector<int> arrival = test::rand_ints(n, 1, gap);
    partial_sum(arrival.begin(), arrival.end(), arrival.begin());
    return arrival;
}

int main() {
    const auto solve = [](int k, vector<int> arrival, vector<int> load) {
        return Solution().busiestServers(k, arrival, load);
    };
    CHECK_EQ(solve(3, {1, 2, 3, 4, 5}, {5, 2, 3, 3, 3}), (vector<int>{1}));
    CHECK_EQ(solve(3, {1, 2, 3, 4}, {1, 2, 1, 2}), (vector<int>{0}));
    CHECK_EQ(solve(3, {1, 2, 3}, {10, 12, 11}), (vector<int>{0, 1, 2}));
    CHECK_EQ(solve(1, {1, 1000000000}, {1000000000, 1000000000}), vector<int>{0});
    for (int round = 0; round < 2000; ++round) {
        const int k = test::rand_int(1, 6), n = test::rand_int(1, 15);
        const auto arrival = random_arrivals(n, 3), load = test::rand_ints(n, 1, 12);
        CHECK_EQ(solve(k, arrival, load), brute(k, arrival, load));
    }
    const int n = 100000;
    const auto arrival = random_arrivals(n, 10000);
    for (int k : {1, 300, n}) {
        const auto load = test::rand_ints(n, 1, 5000 * min(k, 1000));
        CHECK_FAST(test::elapsed_ms([&] { CHECK(!solve(k, arrival, load).empty()); }), 500);
    }
    return test::finish("1606");
}
