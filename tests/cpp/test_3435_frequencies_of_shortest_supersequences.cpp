#include "test_util.h"

#include "../../C++/3435-frequencies-of-shortest-supersequences.cpp"

static vector<vector<int>> solve(vector<string> words) {
    auto result = Solution().supersequences(words);
    sort(result.begin(), result.end());
    return result;
}

static vector<vector<int>> brute(const vector<string>& words) {
    for (int length = 1;; ++length) {
        set<vector<int>> found;
        int limit = 1;
        for (int i = 0; i < length; ++i) limit *= 3;
        for (int code = 0; code < limit; ++code) {
            string text;
            vector<int> freq(26);
            for (int i = 0, rest = code; i < length; ++i, rest /= 3) {
                text += static_cast<char>('a' + rest % 3);
                ++freq[rest % 3];
            }
            const bool covers = all_of(words.begin(), words.end(), [&](const string& w) {
                const size_t first = text.find(w[0]);
                return first != string::npos && text.find(w[1], first + 1) != string::npos;
            });
            if (covers) found.insert(freq);
        }
        if (!found.empty()) return {found.begin(), found.end()};
    }
}

int main() {
    CHECK_EQ(solve({"ab", "ba"}), (vector<vector<int>>{{1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}));
    CHECK_EQ(solve({"aa", "ac"}), (vector<vector<int>>{{2, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}));
    CHECK_EQ(solve({"aa", "bb", "cc"}), (vector<vector<int>>{{2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}));
    for (int mask = 1; mask < 512; ++mask) {
        vector<string> words;
        for (int i = 0; i < 9; ++i) {
            if (mask >> i & 1) words.push_back({static_cast<char>('a' + i / 3), static_cast<char>('a' + i % 3)});
        }
        CHECK_EQ(solve(words), brute(words));
    }
    vector<string> all;
    for (char a = 'a'; a < 'q'; ++a) {
        for (char b = 'a'; b < 'q'; ++b) all.push_back({a, b});
    }
    CHECK_EQ(solve(all).size(), size_t{1});
    vector<string> pairs;
    for (char a = 'a'; a < 'q'; a += 2) {
        pairs.push_back({a, static_cast<char>(a + 1)});
        pairs.push_back({static_cast<char>(a + 1), a});
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(pairs).size(), size_t{256}); }), 200);
    return test::finish("3435");
}
