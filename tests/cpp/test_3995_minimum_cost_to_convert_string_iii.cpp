#include "test_util.h"

#include "../../C++/3995-minimum-cost-to-convert-string-iii.cpp"

static int solve(string source, string target, vector<vector<string>> rules, vector<int> costs) {
    return Solution().minCost(source, target, rules, costs);
}

static int brute(const string& source, const string& target, const vector<vector<string>>& rules,
                 const vector<int>& costs, size_t i) {
    if (i == source.size()) return 0;
    int best = source[i] == target[i] ? brute(source, target, rules, costs, i + 1) : 1000000;
    for (size_t k = 0; k < rules.size(); ++k) {
        const string &pattern = rules[k][0], &replacement = rules[k][1];
        if (target.compare(i, replacement.size(), replacement)) continue;
        int price = costs[k];
        bool fits = true;
        for (size_t j = 0; j < pattern.size(); ++j) {
            price += pattern[j] == '*';
            fits = fits && (pattern[j] == '*' || pattern[j] == source[i + j]);
        }
        if (fits) best = min(best, price + brute(source, target, rules, costs, i + pattern.size()));
    }
    return best;
}

int main() {
    CHECK_EQ(solve("hello", "world", {{"he", "wo"}, {"llo", "rld"}}, {3, 4}), 7);
    CHECK_EQ(solve("cat", "dog", {{"c*t", "dog"}}, {2}), 3);
    CHECK_EQ(solve("test", "next", {{"*e*t", "next"}}, {4}), 6);
    CHECK_EQ(solve("ab", "bc", {{"a*", "bd"}}, {9}), -1);
    int possible = 0;
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 9);
        const string source = test::rand_string(n, "ab"), target = test::rand_string(n, "ab");
        vector<vector<string>> rules;
        for (int k = test::rand_int(1, 8); k > 0; --k) {
            const int size = test::rand_int(1, 3);
            string pattern = test::rand_string(size, "aabb*");
            pattern[test::rand_int(0, size - 1)] = 'a';
            rules.push_back({pattern, test::rand_string(size, "ab")});
        }
        const auto costs = test::rand_ints(static_cast<int>(rules.size()), 1, 9);
        const int expected = brute(source, target, rules, costs, 0);
        possible += expected < 1000000;
        CHECK_EQ(solve(source, target, rules, costs), expected < 1000000 ? expected : -1);
    }
    CHECK(possible > 300);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(string(5000, 'a'), string(5000, 'b'),
                       vector<vector<string>>(200, {string(20, 'a'), string(20, 'b')}), vector<int>(200, 1000)), 250000);
    }), 60);
    return test::finish("3995");
}
