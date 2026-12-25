#include "test_util.h"

#include "../../C++/3563-lexicographically-smallest-string-after-adjacent-removals.cpp"

static string solve(string s) {
    return Solution().lexicographicallySmallestString(s);
}

int main() {
    CHECK_EQ(solve("abc"), "a");
    CHECK_EQ(solve("bcda"), "");
    CHECK_EQ(solve("zdce"), "zdce");
    for (int round = 0; round < 1000; ++round) {
        const string s = test::rand_string(test::rand_int(1, 10), round % 2 ? "abc" : "abyz");
        set<string> seen{s};
        vector<string> stack{s};
        while (!stack.empty()) {
            const string t = stack.back();
            stack.pop_back();
            for (size_t i = 0; i + 1 < t.size(); ++i) {
                const int gap = abs(t[i] - t[i + 1]);
                const string next = t.substr(0, i) + t.substr(i + 2);
                if ((gap == 1 || gap == 25) && seen.insert(next).second) stack.push_back(next);
            }
        }
        CHECK_EQ(solve(s), *seen.begin());
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_string(250, "ab")).size() < 250); }), 100);
    return test::finish("3563");
}
