#include "test_util.h"

#include "../../C++/2954-count-the-number-of-infection-sequences.cpp"

static int solve(int n, vector<int> sick) {
    return Solution().numberOfSequence(n, sick);
}

static int brute(int n, int mask) {
    if (mask == (1 << n) - 1) return 1;
    int total = 0;
    for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) continue;
        if ((i && mask >> (i - 1) & 1) || mask >> (i + 1) & 1) total += brute(n, mask | 1 << i);
    }
    return total;
}

int main() {
    CHECK_EQ(solve(5, {0, 4}), 4);
    CHECK_EQ(solve(4, {1}), 3);
    for (int n = 2; n <= 9; ++n) {
        for (int mask = 1; mask < (1 << n) - 1; ++mask) {
            vector<int> sick;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) sick.push_back(i);
            }
            if (n < 8 || mask % 5 == 0) CHECK_EQ(solve(n, sick), brute(n, mask));
        }
    }
    return test::finish("2954");
}
