#include "test_util.h"

#include "../../C++/3389-minimum-operations-to-make-character-frequencies-equal.cpp"

static int solve(string s) {
    return Solution().makeStringGood(s);
}

// Least cost of turning counts into wanted, trying every number of shifts between neighbours.
static int cost(vector<int> have, const vector<int>& want, size_t i) {
    if (i + 1 == have.size()) return abs(have[i] - want[i]);
    int best = INT_MAX;
    for (int shift = 0; shift <= have[i]; ++shift) {
        auto next = have;
        next[i] -= shift;
        next[i + 1] += shift;
        best = min(best, shift + abs(next[i] - want[i]) + cost(next, want, i + 1));
    }
    return best;
}

int main() {
    CHECK_EQ(solve("acab"), 1);
    CHECK_EQ(solve("wddw"), 0);
    CHECK_EQ(solve("aaabbc"), 2);
    for (int round = 0; round < 300; ++round) {
        // The last letters have no successor beyond z, so the pool ends there.
        const string s = test::rand_string(test::rand_int(3, 9), "wxyz");
        vector<int> have(4);
        for (char c : s) ++have[c - 'w'];
        int best = INT_MAX;
        for (int target = 0; target <= 9; ++target) {
            for (int mask = 0; mask < 16; ++mask) {
                vector<int> want(4);
                for (int c = 0; c < 4; ++c) want[c] = mask >> c & 1 ? target : 0;
                best = min(best, cost(have, want, 0));
            }
        }
        CHECK_EQ(solve(s), best);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(20000, 'a')), 0); }), 50);
    return test::finish("3389");
}
