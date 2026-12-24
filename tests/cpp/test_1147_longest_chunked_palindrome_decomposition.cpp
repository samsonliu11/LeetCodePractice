#include "test_util.h"

#include "../../C++/1147-longest-chunked-palindrome-decomposition.cpp"

static int brute(const string& s) {
    if (s.empty()) return 0;
    int best = 1;
    for (size_t length = 1; 2 * length <= s.size(); ++length)
        if (s.substr(0, length) == s.substr(s.size() - length))
            best = max(best, 2 + brute(s.substr(length, s.size() - 2 * length)));
    return best;
}

int main() {
    const auto solve = [](const string& text) { return Solution().longestDecomposition(text); };
    CHECK_EQ(solve("ghiabcdefhelloadamhelloabcdefghi"), 7);
    CHECK_EQ(solve("merchant"), 1);
    CHECK_EQ(solve("antaprezatepzapreanta"), 11);
    CHECK_EQ(solve("a"), 1);
    for (int round = 0; round < 3000; ++round) {
        // Mirrored chunks make deep decompositions likely.
        string text = test::rand_string(test::rand_int(1, 3), "ab");
        for (int i = test::rand_int(0, 4); i > 0; --i) {
            const auto chunk = test::rand_string(test::rand_int(1, 3), "ab");
            text = chunk + text + chunk;
        }
        CHECK_EQ(solve(text), brute(text));
    }
    CHECK_EQ(solve(string(1000, 'a')), 1000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(999, 'a') + "b"), 1); }), 10);
    return test::finish("1147");
}
