#include "test_util.h"

#include "../../C++/0839-similar-string-groups.cpp"

static bool one_swap(string a, const string& b) {
    if (a == b) return true;
    for (size_t i = 0; i < a.size(); ++i) {
        for (size_t j = 0; j < i; ++j) {
            swap(a[i], a[j]);
            if (a == b) return true;
            swap(a[i], a[j]);
        }
    }
    return false;
}

static int brute(const vector<string>& strs) {
    vector<int> label(strs.size());
    iota(label.begin(), label.end(), 0);
    for (size_t round = 0; round < strs.size(); ++round) {
        for (size_t i = 0; i < strs.size(); ++i) {
            for (size_t j = 0; j < strs.size(); ++j) {
                if (one_swap(strs[i], strs[j])) label[i] = min(label[i], label[j]);
            }
        }
    }
    return static_cast<int>(set<int>(label.begin(), label.end()).size());
}

int main() {
    const auto solve = [](vector<string> strs) { return Solution().numSimilarGroups(strs); };
    CHECK_EQ(solve({"tars", "rats", "arts", "star"}), 2);
    CHECK_EQ(solve({"omv", "ovm"}), 1);
    for (int round = 0; round < 400; ++round) {
        string word = test::rand_string(test::rand_int(1, 6), "abcd");
        vector<string> strs(test::rand_int(1, 8));
        for (auto& s : strs) {
            shuffle(word.begin(), word.end(), test::rng());
            s = word;
        }
        CHECK_EQ(solve(strs), brute(strs));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<string>(300, string(300, 'a'))), 1);
        vector<string> apart;
        for (int i = 0; i < 100; ++i) apart.push_back(string(297, 'a').insert(3 * i % 290, "bcd"));
        CHECK(solve(apart) >= 1);
    }), 200);
    return test::finish("0839");
}
