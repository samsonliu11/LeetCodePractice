#include "test_util.h"
#include "../../C++/0039-combination-sum.cpp"

using Combos = vector<vector<int>>;

static Combos normalize(Combos combos) {
    for (auto& combo : combos) sort(combo.begin(), combo.end());
    sort(combos.begin(), combos.end());
    return combos;
}

// Reference: unbounded-knapsack style set construction over sums.
static Combos brute(const vector<int>& candidates, int target) {
    vector<set<vector<int>>> ways(target + 1);
    ways[0].insert(vector<int>{});
    for (int sum = 1; sum <= target; ++sum) {
        for (int c : candidates) {
            if (c > sum) continue;
            for (auto combo : ways[sum - c]) {
                combo.insert(upper_bound(combo.begin(), combo.end(), c), c);
                ways[sum].insert(combo);
            }
        }
    }
    return Combos(ways[target].begin(), ways[target].end());
}

static void check(vector<int> candidates, int target) {
    const Combos expected = brute(candidates, target);
    const Combos got = normalize(Solution().combinationSum(candidates, target));
    CHECK(adjacent_find(got.begin(), got.end()) == got.end());
    CHECK(got == expected);
}

int main() {
    {
        vector<int> c = {2, 3, 6, 7};
        CHECK(normalize(Solution().combinationSum(c, 7)) == Combos({{2, 2, 3}, {7}}));
    }
    {
        vector<int> c = {2, 3, 5};
        CHECK(normalize(Solution().combinationSum(c, 8)) == Combos({{2, 2, 2, 2}, {2, 3, 3}, {3, 5}}));
    }
    {
        vector<int> c = {2};
        CHECK(Solution().combinationSum(c, 1).empty());
    }

    check({40}, 40);
    check({39, 40}, 1);
    check({7, 3, 2}, 18);
    check({2, 4, 8, 16, 32}, 40);

    for (int iter = 0; iter < 600; ++iter) {
        set<int> values;
        const int n = test::rand_int(1, 8);
        while (static_cast<int>(values.size()) < n) values.insert(test::rand_int(2, 40));
        vector<int> candidates(values.begin(), values.end());
        shuffle(candidates.begin(), candidates.end(), test::rng());
        check(candidates, test::rand_int(1, 40));
    }

    vector<int> all(30);
    iota(all.begin(), all.end(), 2);
    check(all, 30);

    return test::finish("0039");
}
