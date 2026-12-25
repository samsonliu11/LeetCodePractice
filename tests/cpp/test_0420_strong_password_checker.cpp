#include "test_util.h"

#include "../../C++/0420-strong-password-checker.cpp"

// Edit distance to the automaton of strong passwords, over two letters of every kind.
static int brute(const string& password) {
    const string letters = "abAB01.";
    const auto kind = [](char c) { return islower(c) ? 1 : isupper(c) ? 2 : isdigit(c) ? 4 : 0; };
    const int n = static_cast<int>(password.size()), huge = 1000;
    using Layer = vector<array<array<array<int, 8>, 3>, 8>>;
    // cost[i][last][run][kinds]: i letters consumed, for one output length at a time.
    array<array<array<int, 8>, 3>, 8> blank;
    for (auto& a : blank) for (auto& b : a) b.fill(huge);
    Layer now(n + 1, blank);
    for (int i = 0; i <= n; ++i) now[i][7][0][0] = i;
    int best = huge;
    for (int length = 0; length <= 20; ++length) {
        Layer next(n + 1, blank);
        for (int i = 0; i <= n; ++i) {
            for (int last = 0; last < 8; ++last) {
                for (int run = 0; run < 3; ++run) {
                    for (int kinds = 0; kinds < 8; ++kinds) {
                        const int cost = now[i][last][run][kinds];
                        if (cost >= huge) continue;
                        if (i == n && length >= 6 && kinds == 7) best = min(best, cost);
                        if (i < n) {
                            int& skip = now[i + 1][last][run][kinds];
                            skip = min(skip, cost + 1);
                        }
                        for (int c = 0; c < 7; ++c) {
                            const int longer = c == last ? run + 1 : 1;
                            if (longer == 3) continue;
                            const int all = kinds | kind(letters[c]);
                            int& insert = next[i][c][longer][all];
                            insert = min(insert, cost + 1);
                            if (i == n) continue;
                            int& keep = next[i + 1][c][longer][all];
                            keep = min(keep, cost + (password[i] != letters[c]));
                        }
                    }
                }
            }
        }
        now = next;
    }
    return best;
}

int main() {
    const auto solve = [](string password) { return Solution().strongPasswordChecker(password); };
    CHECK_EQ(solve("a"), 5);
    CHECK_EQ(solve("aA1"), 3);
    CHECK_EQ(solve("1337C0d3"), 0);
    CHECK_EQ(solve(string(50, 'a')), brute(string(50, 'a')));
    for (int round = 0; round < 250; ++round) {
        const int n = round % 5 == 0 ? test::rand_int(1, 6) : test::rand_int(5, 50);
        const string letters = round % 3 == 0 ? "ab" : "abAB01.";
        string password;
        while (static_cast<int>(password.size()) < n) {
            const char c = letters[test::rand_int(0, static_cast<int>(letters.size()) - 1)];
            password += string(test::rand_int(1, round % 2 ? 9 : 4), c);
        }
        password.resize(n);
        CHECK_EQ(solve(password), brute(password));
    }
    return test::finish("0420");
}
