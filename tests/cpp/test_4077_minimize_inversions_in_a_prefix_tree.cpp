#include "test_util.h"

#include "../../C++/4077-minimize-inversions-in-a-prefix-tree.cpp"

static int solve(vector<string> words, vector<int> target) {
    return Solution().minInversions(words, target);
}

static void orders(const vector<string>& words, const string& prefix, vector<vector<int>>& out) {
    vector<vector<int>> heads(1);
    vector<vector<vector<int>>> children;
    for (size_t i = 0; i < words.size(); ++i) {
        if (words[i] == prefix) heads[0].push_back(static_cast<int>(i));
    }
    for (char c = 'a'; c <= 'j'; ++c) {
        const string next = prefix + c;
        if (none_of(words.begin(), words.end(), [&](const string& w) { return w.rfind(next, 0) == 0; })) continue;
        children.emplace_back();
        orders(words, next, children.back());
    }
    vector<int> perm(children.size());
    iota(perm.begin(), perm.end(), 0);
    do {
        auto partial = heads;
        for (int c : perm) {
            vector<vector<int>> grown;
            for (const auto& head : partial) {
                for (const auto& tail : children[c]) {
                    grown.push_back(head);
                    grown.back().insert(grown.back().end(), tail.begin(), tail.end());
                }
            }
            partial.swap(grown);
        }
        out.insert(out.end(), partial.begin(), partial.end());
    } while (next_permutation(perm.begin(), perm.end()));
}

int main() {
    CHECK_EQ(solve({"bad", "bag", "fig", "fed"}, {3, 1, 0, 2}), 2);
    CHECK_EQ(solve({"ab", "ac", "ba", "bc"}, {0, 3, 1, 2}), 1);
    for (int round = 0; round < 500; ++round) {
        set<string> chosen;
        const int wanted = test::rand_int(1, 6);
        while (static_cast<int>(chosen.size()) < wanted) chosen.insert(test::rand_string(test::rand_int(1, 4), "abc"));
        vector<string> words(chosen.begin(), chosen.end());
        shuffle(words.begin(), words.end(), test::rng());
        vector<int> target(wanted), position(wanted);
        iota(target.begin(), target.end(), 0);
        shuffle(target.begin(), target.end(), test::rng());
        for (int i = 0; i < wanted; ++i) position[target[i]] = i;
        vector<vector<int>> all;
        orders(words, "", all);
        long long best = LLONG_MAX;
        for (const auto& order : all) {
            long long count = 0;
            for (int a = 0; a < wanted; ++a) {
                for (int b = a + 1; b < wanted; ++b) count += position[order[a]] > position[order[b]];
            }
            best = min(best, count);
        }
        CHECK_EQ(solve(words, target), best);
    }
    vector<string> words;
    for (int i = 0; i < 10000; ++i) {
        string word = "aaaaaaaaaaaaaaaa";
        for (int rest = i, d = 0; d < 4; ++d, rest /= 10) word += static_cast<char>('a' + rest % 10);
        words.push_back(word);
    }
    vector<int> target(10000);
    iota(target.begin(), target.end(), 0);
    shuffle(target.begin(), target.end(), test::rng());
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(words, target) > 0); }), 600);
    return test::finish("4077");
}
