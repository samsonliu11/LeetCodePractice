#include "test_util.h"

#include "../../C++/2213-longest-substring-of-one-repeating-character.cpp"

static vector<int> brute(string s, const string& letters, const vector<int>& indices) {
    vector<int> lengths;
    for (size_t q = 0; q < indices.size(); ++q) {
        s[indices[q]] = letters[q];
        int best = 0, run = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            run = i > 0 && s[i] == s[i - 1] ? run + 1 : 1;
            best = max(best, run);
        }
        lengths.push_back(best);
    }
    return lengths;
}

int main() {
    const auto solve = [](string s, string queryCharacters, vector<int> queryIndices) {
        return Solution().longestRepeating(s, queryCharacters, queryIndices);
    };
    CHECK_EQ(solve("babacc", "bcb", {1, 3, 3}), (vector<int>{3, 3, 4}));
    CHECK_EQ(solve("abyzz", "aa", {2, 1}), (vector<int>{2, 3}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 20), k = test::rand_int(1, 10);
        const auto s = test::rand_string(n, "ab"), letters = test::rand_string(k, round % 2 ? "ab" : "abc");
        const auto indices = test::rand_ints(k, 0, n - 1);
        CHECK_EQ(solve(s, letters, indices), brute(s, letters, indices));
    }
    const auto indices = test::rand_ints(100000, 0, 99999);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(string(100000, 'a'), string(100000, 'a'), indices) == vector<int>(100000, 100000));
        CHECK(solve(string(100000, 'a'), test::rand_string(100000, "az"), indices).back() > 0);
    }), 600);
    return test::finish("2213");
}
