#include "test_util.h"

#include "../../C++/3474-lexicographically-smallest-generated-string.cpp"

static string solve(string str1, string str2) {
    return Solution().generateString(str1, str2);
}

int main() {
    CHECK_EQ(solve("TFTF", "ab"), string("ababa"));
    CHECK_EQ(solve("TFTF", "abc"), string());
    CHECK_EQ(solve("F", "d"), string("a"));
    int possible = 0;
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 5), m = test::rand_int(1, 4), size = n + m - 1;
        const string marks = test::rand_string(n, "TFFF"), pattern = test::rand_string(m, "aab");
        string best;
        int limit = 1;
        for (int i = 0; i < size; ++i) limit *= 3;
        for (int code = 0; code < limit && best.empty(); ++code) {
            string word(size, 'a');
            for (int i = size - 1, rest = code; i >= 0; --i, rest /= 3) word[i] = static_cast<char>('a' + rest % 3);
            bool good = true;
            for (int i = 0; i < n; ++i) good = good && (word.compare(i, m, pattern) == 0) == (marks[i] == 'T');
            if (good) best = word;
        }
        possible += !best.empty();
        CHECK_EQ(solve(marks, pattern), best);
    }
    CHECK(possible > 200);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(string(10000, 'F'), string(500, 'a')).size() == 10499);
        CHECK(solve(string(10000, 'T'), string(500, 'a')).size() == 10499);
    }), 100);
    return test::finish("3474");
}
