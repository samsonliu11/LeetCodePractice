#include "test_util.h"

#include "../../C++/0517-super-washing-machines.cpp"

// Breadth-first search over all simultaneous moves.
static int brute(const vector<int>& machines) {
    const int n = machines.size();
    set<vector<int>> seen{machines};
    vector<vector<int>> layer{machines};
    for (int moves = 0; !layer.empty(); ++moves) {
        vector<vector<int>> next;
        for (const auto& state : layer) {
            if (count(state.begin(), state.end(), state[0]) == n) return moves;
            for (int code = 1; code < static_cast<int>(lround(pow(3, n))); ++code) {
                auto to = state;
                bool legal = true;
                for (int i = 0, rest = code; i < n; ++i, rest /= 3) {
                    if (rest % 3 == 0) continue;
                    const int j = rest % 3 == 1 ? i - 1 : i + 1;
                    legal = legal && j >= 0 && j < n && state[i] > 0;
                    if (!legal) break;
                    --to[i];
                    ++to[j];
                }
                if (legal && seen.insert(to).second) next.push_back(to);
            }
        }
        layer.swap(next);
    }
    return -1;
}

int main() {
    const auto solve = [](vector<int> machines) { return Solution().findMinMoves(machines); };
    CHECK_EQ(solve({1, 0, 5}), 3);
    CHECK_EQ(solve({0, 3, 0}), 2);
    CHECK_EQ(solve({0, 2, 0}), -1);
    for (int round = 0; round < 250; ++round) {
        const auto machines = test::rand_ints(test::rand_int(1, 4), 0, 4);
        CHECK_EQ(solve(machines), brute(machines));
    }
    vector<int> heap(10000);
    heap.back() = 100000;
    CHECK_EQ(solve(heap), 99990);
    CHECK_EQ(solve(vector<int>(10000, 100000)), 0);
    return test::finish("0517");
}
