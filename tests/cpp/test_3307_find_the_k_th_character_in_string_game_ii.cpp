#include "test_util.h"

#include "../../C++/3307-find-the-k-th-character-in-string-game-ii.cpp"

static char solve(long long k, vector<int> operations) {
    return Solution().kthCharacter(k, operations);
}

int main() {
    CHECK_EQ(solve(5LL, {0, 0, 0}), 'a');
    CHECK_EQ(solve(10LL, {0, 1, 0, 1}), 'b');
    for (int round = 0; round < 200; ++round) {
        vector<int> operations(test::rand_int(1, 9));
        for (int& x : operations) x = test::rand_int(0, 1);
        string word = "a";
        for (int x : operations) {
            string copy = word;
            for (char& c : copy) c = static_cast<char>('a' + (c - 'a' + x) % 26);
            word += copy;
        }
        for (size_t i = 0; i < word.size(); i += 1 + word.size() / 40) CHECK_EQ(solve(static_cast<long long>(i) + 1, operations), word[i]);
    }
    CHECK_EQ(solve(1LL << 40, vector<int>(100, 1)), static_cast<char>('a' + 40 % 26));
    return test::finish("3307");
}
