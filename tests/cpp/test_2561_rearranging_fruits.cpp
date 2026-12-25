#include "test_util.h"

#include "../../C++/2561-rearranging-fruits.cpp"

static long long solve(vector<int> basket1, vector<int> basket2) {
    return Solution().minCost(basket1, basket2);
}

int main() {
    CHECK_EQ(solve({4, 2, 2, 2}, {1, 4, 1, 2}), 1LL);
    CHECK_EQ(solve({2, 3, 4, 1}, {3, 2, 5, 1}), -1LL);
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(1, 4);
        auto a = test::rand_ints(n, 1, 9), b = test::rand_ints(n, 1, 9);
        if (round % 4) {
            // Mostly solvable: every cost appears an even number of times in total.
            vector<int> all;
            for (int i = 0; i < n; ++i) all.insert(all.end(), 2, test::rand_int(1, 9));
            shuffle(all.begin(), all.end(), test::rng());
            a.assign(all.begin(), all.begin() + n);
            b.assign(all.begin() + n, all.end());
        }
        using State = pair<vector<int>, vector<int>>;
        const auto normal = [](State s) {
            sort(s.first.begin(), s.first.end());
            sort(s.second.begin(), s.second.end());
            return s;
        };
        map<State, long long> cost{{normal({a, b}), 0}};
        set<pair<long long, State>> todo{{0, normal({a, b})}};
        long long expected = -1;
        while (!todo.empty()) {
            const auto [paid, state] = *todo.begin();
            todo.erase(todo.begin());
            if (cost[state] < paid) continue;
            if (state.first == state.second) {
                expected = paid;
                break;
            }
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    auto next = state;
                    swap(next.first[i], next.second[j]);
                    next = normal(next);
                    const long long price = paid + min(state.first[i], state.second[j]);
                    const auto [it, fresh] = cost.emplace(next, price);
                    if (!fresh && it->second <= price) continue;
                    it->second = price;
                    todo.emplace(price, next);
                }
            }
        }
        CHECK_EQ(solve(a, b), expected);
    }
    return test::finish("2561");
}
