#include "test_util.h"

#include "../../C++/2663-lexicographically-smallest-beautiful-string.cpp"

static string solve(string s, int k) {
    return Solution().smallestBeautifulString(s, k);
}

int main() {
    CHECK_EQ(solve("abcz", 26), "abda");
    CHECK_EQ(solve("dc", 4), "");
    for (const int k : {4, 5}) {
        for (int n = 1; n <= 6; ++n) {
            string last, text(n, 'a');
            // Enumerate all strings in order and link consecutive beautiful ones.
            while (true) {
                bool good = true;
                for (int i = 1; i < n; ++i) good = good && text[i] != text[i - 1] && (i < 2 || text[i] != text[i - 2]);
                if (good) {
                    if (!last.empty()) CHECK_EQ(solve(last, k), text);
                    last = text;
                }
                int i = n - 1;
                while (i >= 0 && text[i] == 'a' + k - 1) text[i--] = 'a';
                if (i < 0) break;
                ++text[i];
            }
            CHECK_EQ(solve(last, k), string());
        }
    }
    return test::finish("2663");
}
