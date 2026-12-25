#include "test_util.h"

#include "../../C++/2350-shortest-impossible-sequence-of-rolls.cpp"

static int solve(vector<int> rolls, int k) {
    return Solution().shortestSequence(rolls, k);
}

int main() {
    CHECK_EQ(solve({4, 2, 1, 2, 3, 3, 2, 4, 1}, 4), 3);
    CHECK_EQ(solve({1, 1, 2, 2}, 2), 2);
    CHECK_EQ(solve({1, 1, 3, 2, 2, 2, 3, 3}, 4), 1);
    for (int round = 0; round < 600; ++round) {
        const int k = test::rand_int(1, 3), n = test::rand_int(1, 11);
        const auto rolls = test::rand_ints(n, 1, k);
        int expected = 0;
        for (int length = 1, codes = k; !expected; ++length, codes *= k) {
            for (int code = 0; code < codes && !expected; ++code) {
                size_t at = 0;
                int found = 0;
                for (int i = 0, rest = code; i < length; ++i, rest /= k) {
                    while (at < rolls.size() && rolls[at] != rest % k + 1) ++at;
                    if (at < rolls.size()) ++found, ++at;
                }
                if (found < length) expected = length;
            }
        }
        CHECK_EQ(solve(rolls, k), expected);
    }
    return test::finish("2350");
}
