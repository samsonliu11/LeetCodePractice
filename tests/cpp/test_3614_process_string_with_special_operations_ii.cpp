#include "test_util.h"

#include "../../C++/3614-process-string-with-special-operations-ii.cpp"

static char solve(string s, long long k) {
    return Solution().processStr(s, k);
}

int main() {
    CHECK_EQ(solve("a#b%*", 1LL), 'a');
    CHECK_EQ(solve("cd%#*#", 3LL), 'd');
    CHECK_EQ(solve("z*#", 0LL), '.');
    for (int round = 0; round < 1500; ++round) {
        const string s = test::rand_string(test::rand_int(1, 12), "abcd*#%");
        string text;
        for (char c : s) {
            if (c == '*') text = text.substr(0, text.empty() ? 0 : text.size() - 1);
            else if (c == '#') text += text;
            else if (c == '%') reverse(text.begin(), text.end());
            else text += c;
        }
        for (size_t k = 0; k <= text.size() && k < 50; ++k) {
            CHECK_EQ(static_cast<int>(solve(s, static_cast<long long>(k))), static_cast<int>(k < text.size() ? text[k] : '.'));
        }
    }
    CHECK(solve("ab" + string(48, '#'), 562949953421311LL) == 'b');
    return test::finish("3614");
}
