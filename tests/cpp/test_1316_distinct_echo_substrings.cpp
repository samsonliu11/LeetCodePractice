#include "test_util.h"

#include "../../C++/1316-distinct-echo-substrings.cpp"

static int brute(const string& text) {
    set<string> echoes;
    for (size_t i = 0; i < text.size(); ++i) {
        for (size_t half = 1; i + 2 * half <= text.size(); ++half) {
            if (text.substr(i, half) == text.substr(i + half, half)) echoes.insert(text.substr(i, 2 * half));
        }
    }
    return static_cast<int>(echoes.size());
}

int main() {
    const auto solve = [](string text) { return Solution().distinctEchoSubstrings(text); };
    CHECK_EQ(solve("abcabcabc"), 3);
    CHECK_EQ(solve("leetcodeleetcode"), 2);
    for (int round = 0; round < 3000; ++round) {
        const auto text = test::rand_string(test::rand_int(1, 25), round % 2 ? "ab" : "abc");
        CHECK_EQ(solve(text), brute(text));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(2000, 'a')), 1000); }), 300);
    return test::finish("1316");
}
