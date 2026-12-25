#include "test_util.h"

#include "../../C++/1815-maximum-number-of-groups-getting-fresh-donuts.cpp"

static int brute(int batch, vector<int> groups) {
    sort(groups.begin(), groups.end());
    int best = 0;
    do {
        int happy = 0;
        long long served = 0;
        for (int group : groups) {
            happy += served % batch == 0;
            served += group;
        }
        best = max(best, happy);
    } while (next_permutation(groups.begin(), groups.end()));
    return best;
}

int main() {
    const auto solve = [](int batchSize, vector<int> groups) {
        return Solution().maxHappyGroups(batchSize, groups);
    };
    CHECK_EQ(solve(3, {1, 2, 3, 4, 5, 6}), 4);
    CHECK_EQ(solve(4, {1, 3, 2, 5, 2, 2, 1, 6}), 4);
    for (int round = 0; round < 400; ++round) {
        const int batch = test::rand_int(1, 9);
        const auto groups = test::rand_ints(test::rand_int(1, 7), 1, 12);
        CHECK_EQ(solve(batch, groups), brute(batch, groups));
    }
    // Four residues without complements maximize the number of states.
    vector<int> wide;
    for (int i = 0; i < 30; ++i) wide.push_back(i % 4 + 1);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(9, wide) >= 8); }), 500);
    return test::finish("1815");
}
