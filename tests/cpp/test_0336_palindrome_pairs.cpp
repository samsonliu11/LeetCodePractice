#include "test_util.h"
#include "../../C++/0336-palindrome-pairs.cpp"

static vector<vector<int>> brute(const vector<string>& words) {
    vector<vector<int>> out;
    for (int i = 0; i < (int)words.size(); ++i)
        for (int j = 0; j < (int)words.size(); ++j) {
            if (i == j) continue;
            const string s = words[i] + words[j];
            if (equal(s.begin(), s.end(), s.rbegin())) out.push_back({i, j});
        }
    return out;
}

static vector<vector<int>> sorted(vector<vector<int>> v) {
    sort(v.begin(), v.end());
    return v;
}

int main() {
    {
        vector<string> w = {"abcd", "dcba", "lls", "s", "sssll"};
        CHECK_EQ(sorted(Solution().palindromePairs(w)), (vector<vector<int>>{{0, 1}, {1, 0}, {2, 4}, {3, 2}}));
    }
    {
        vector<string> w = {"bat", "tab", "cat"};
        CHECK_EQ(sorted(Solution().palindromePairs(w)), (vector<vector<int>>{{0, 1}, {1, 0}}));
    }
    {
        vector<string> w = {"a", ""};
        CHECK_EQ(sorted(Solution().palindromePairs(w)), (vector<vector<int>>{{0, 1}, {1, 0}}));
    }
    {
        vector<string> w = {"abc"};
        CHECK_EQ(sorted(Solution().palindromePairs(w)), (vector<vector<int>>{}));
    }

    for (int iter = 0; iter < 1500; ++iter) {
        set<string> uniq;
        const int n = test::rand_int(1, 10);
        while ((int)uniq.size() < n) {
            string s(test::rand_int(0, 4), ' ');
            for (char& c : s) c = "ab"[test::rand_int(0, 1)];
            uniq.insert(s);
            if (uniq.size() >= 31) break;
        }
        vector<string> w(uniq.begin(), uniq.end());
        shuffle(w.begin(), w.end(), test::rng());
        CHECK_EQ(sorted(Solution().palindromePairs(w)), sorted(brute(w)));
    }

    set<string> uniq;
    while (uniq.size() < 5000) {
        string s(300, 'a');
        for (int i = 0; i < 3; ++i) s[test::rand_int(0, 299)] = "bc"[test::rand_int(0, 1)];
        uniq.insert(s);
    }
    vector<string> w(uniq.begin(), uniq.end());
    vector<vector<int>> out;
    const double ms = test::elapsed_ms([&] { out = Solution().palindromePairs(w); });
    CHECK(out.size() < 25000000);
    CHECK_FAST(ms, 4000.0);
    return test::finish("0336");
}
