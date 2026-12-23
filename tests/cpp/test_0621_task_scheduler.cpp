#include "test_util.h"

#include "../../C++/0621-task-scheduler.cpp"

// Exhaustive search over (remaining counts, cooldown left) for three task types.
using State = pair<array<int, 3>, array<int, 3>>;
static int search(const State& state, int n, map<State, int>& memo) {
    if (state.first == array<int, 3>{}) return 0;
    const auto it = memo.find(state);
    if (it != memo.end()) return it->second;
    State waited = state;
    for (int& left : waited.second) left = max(0, left - 1);
    int best = INT_MAX;
    // Idling only helps while some task is still cooling down.
    if (waited.second != state.second) best = search(waited, n, memo);
    for (int task = 0; task < 3; ++task) {
        if (!state.first[task] || state.second[task]) continue;
        State next = waited;
        --next.first[task];
        next.second[task] = n;
        best = min(best, search(next, n, memo));
    }
    return memo[state] = best + 1;
}

static int solve(const string& text, int n) {
    vector<char> tasks(text.begin(), text.end());
    return Solution().leastInterval(tasks, n);
}

int main() {
    CHECK_EQ(solve("AAABBB", 2), 8);
    CHECK_EQ(solve("ACABDB", 1), 6);
    CHECK_EQ(solve("AAABBB", 3), 10);
    CHECK_EQ(solve("Z", 100), 1);
    CHECK_EQ(solve("AAAA", 0), 4);
    for (int a = 0; a <= 3; ++a) {
        for (int b = 0; b <= 3; ++b) {
            for (int c = 0; c <= 3; ++c) {
                if (a + b + c == 0) continue;
                for (int n = 0; n <= 4; ++n) {
                    map<State, int> memo;
                    const int expected = search({{a, b, c}, {}}, n, memo);
                    CHECK_EQ(solve(string(a, 'A') + string(b, 'B') + string(c, 'C'), n), expected);
                }
            }
        }
    }
    CHECK_EQ(solve(string(10000, 'A'), 100), 9999 * 101 + 1);
    return test::finish("0621");
}
