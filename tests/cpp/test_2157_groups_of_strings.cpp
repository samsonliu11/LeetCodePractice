#include "test_util.h"

#include "../../C++/2157-groups-of-strings.cpp"

static vector<int> solve(vector<string> words) {
    return Solution().groupStrings(words);
}

static vector<int> brute(const vector<string>& words) {
    const int n = static_cast<int>(words.size());
    vector<bitset<26>> sets(n);
    for (int i = 0; i < n; ++i) {
        for (char c : words[i]) sets[i].set(c - 'a');
    }
    vector<bool> seen(n);
    int groups = 0, largest = 0;
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        vector<int> group{s};
        seen[s] = true;
        for (size_t i = 0; i < group.size(); ++i) {
            for (int j = 0; j < n; ++j) {
                const auto &a = sets[group[i]], &b = sets[j];
                const size_t added = (b & ~a).count(), removed = (a & ~b).count();
                if (seen[j] || added > 1 || removed > 1) continue;
                seen[j] = true;
                group.push_back(j);
            }
        }
        ++groups;
        largest = max(largest, static_cast<int>(group.size()));
    }
    return {groups, largest};
}

int main() {
    CHECK_EQ(solve({"a", "b", "ab", "cde"}), (vector<int>{2, 3}));
    CHECK_EQ(solve({"a", "ab", "abc"}), (vector<int>{1, 3}));
    const auto word = [](int letters, int percent) {
        string text;
        while (text.empty()) {
            for (int c = 0; c < letters; ++c) {
                if (test::rand_int(1, 100) <= percent) text += static_cast<char>('a' + c);
            }
        }
        shuffle(text.begin(), text.end(), test::rng());
        return text;
    };
    for (int round = 0; round < 1500; ++round) {
        const int letters = test::rand_int(1, 9), percent = test::rand_int(20, 70);
        vector<string> words(test::rand_int(1, 14));
        for (auto& text : words) text = word(letters, percent);
        CHECK_EQ(solve(words), brute(words));
    }
    vector<string> words(20000);
    for (auto& text : words) text = word(26, 95);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(words)[1] >= 1); }), 600);
    return test::finish("2157");
}
