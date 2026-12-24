#include "test_util.h"

#include "../../C++/0488-zuma-game.cpp"

// Plain exhaustive search with the removal rule applied literally.
static string settle(string row) {
    for (size_t i = 0; i < row.size();) {
        size_t j = i;
        while (j < row.size() && row[j] == row[i]) ++j;
        if (j - i >= 3) {
            row.erase(i, j - i);
            i = 0;
        } else {
            i = j;
        }
    }
    return row;
}

static int brute(const string& board, string hand) {
    sort(hand.begin(), hand.end());
    map<pair<string, string>, int> memo;
    const function<int(const string&, const string&)> best = [&](const string& row, const string& held) -> int {
        if (row.empty()) return 0;
        if (held.empty()) return 100;
        const auto [it, inserted] = memo.try_emplace({row, held}, 100);
        if (!inserted) return it->second;
        int result = 100;
        for (size_t h = 0; h < held.size(); ++h)
            for (size_t at = 0; at <= row.size(); ++at) {
                string next = row, rest = held;
                next.insert(at, 1, held[h]);
                rest.erase(h, 1);
                result = min(result, 1 + best(settle(next), rest));
            }
        return memo[{row, held}] = result;
    };
    const int steps = best(board, hand);
    return steps >= 100 ? -1 : steps;
}

int main() {
    const auto solve = [](const string& board, const string& hand) { return Solution().findMinStep(board, hand); };
    CHECK_EQ(solve("WRRBBW", "RB"), -1);
    CHECK_EQ(solve("WWRRBBWW", "WRBRW"), 2);
    CHECK_EQ(solve("G", "GGGGG"), 2);
    // Cases that defeat the greedy "complete a group" strategy.
    CHECK_EQ(solve("RRWWRRBBRR", "WB"), 2);
    CHECK_EQ(solve("RRYGGYYRRYYGGYRR", "GGBBB"), 5);
    int solvable = 0;
    for (int round = 0; round < 1500; ++round) {
        const string colors = round % 3 == 0 ? "RB" : round % 3 == 1 ? "RBW" : "RYBGW";
        string board;
        for (int i = test::rand_int(1, 9); i > 0; --i) {
            board += test::rand_string(1, colors);
            if (settle(board) != board) board.pop_back();
        }
        const auto hand = test::rand_string(test::rand_int(1, 4), colors);
        const int expected = brute(board, hand);
        solvable += expected > 0;
        CHECK_EQ(solve(board, hand), expected);
    }
    CHECK(solvable > 100);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve("RYBGWRYBGWRYBGWR", "RYBGW"), -1); }), 3000);
    return test::finish("0488");
}
