#include "test_util.h"

#include "../../C++/2983-palindrome-rearrangement-queries.cpp"

static vector<bool> solve(string s, vector<vector<int>> queries) {
    return Solution().canMakePalindromeQueries(s, queries);
}

int main() {
    CHECK_EQ(solve("abcabc", {{1, 1, 3, 5}, {0, 2, 5, 5}}), (vector<bool>{true, true}));
    CHECK_EQ(solve("abbcdecbba", {{0, 2, 7, 9}}), (vector<bool>{false}));
    CHECK_EQ(solve("acbcab", {{1, 2, 4, 5}}), (vector<bool>{true}));
    int possible = 0;
    for (int round = 0; round < 1500; ++round) {
        const int half = test::rand_int(1, 5), n = 2 * half;
        string s = test::rand_string(half, "ab");
        string mirrored(s.rbegin(), s.rend());
        if (round % 3) shuffle(mirrored.begin(), mirrored.end(), test::rng());
        s += mirrored;
        int a = test::rand_int(0, half - 1), b = test::rand_int(a, half - 1);
        int c = test::rand_int(half, n - 1), d = test::rand_int(c, n - 1);
        string x = s;
        bool expected = false;
        sort(x.begin() + a, x.begin() + b + 1);
        do {
            string y = x;
            sort(y.begin() + c, y.begin() + d + 1);
            do expected = expected || equal(y.begin(), y.end(), y.rbegin());
            while (next_permutation(y.begin() + c, y.begin() + d + 1));
        } while (next_permutation(x.begin() + a, x.begin() + b + 1));
        possible += expected;
        CHECK_EQ(solve(s, {{a, b, c, d}}), vector<bool>{expected});
    }
    CHECK(possible > 200 && possible < 1300);
    return test::finish("2983");
}
