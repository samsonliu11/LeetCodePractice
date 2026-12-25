#include "test_util.h"

#include "../../C++/2156-find-substring-with-given-hash-value.cpp"

static string solve(string s, int power, int modulo, int k, int hashValue) {
    return Solution().subStrHash(s, power, modulo, k, hashValue);
}

int main() {
    CHECK_EQ(solve("leetcode", 7, 20, 2, 0), "ee");
    CHECK_EQ(solve("fbxzaad", 31, 100, 3, 32), "fbx");
    for (int round = 0; round < 3000; ++round) {
        const string s = test::rand_string(test::rand_int(1, 12), "abcxyz");
        const int n = static_cast<int>(s.size()), k = test::rand_int(1, n);
        const bool big = round % 2;
        const int power = test::rand_int(1, big ? 1000000000 : 9), modulo = test::rand_int(1, big ? 1000000000 : 30);
        const auto hash = [&](const string& t) {
            long long sum = 0, weight = 1;
            for (char c : t) {
                sum = (sum + (c - 'a' + 1) * weight) % modulo;
                weight = weight * power % modulo;
            }
            return static_cast<int>(sum);
        };
        const int goal = hash(s.substr(test::rand_int(0, n - k), k));
        int first = 0;
        while (hash(s.substr(first, k)) != goal) ++first;
        CHECK_EQ(solve(s, power, modulo, k, goal), s.substr(first, k));
    }
    return test::finish("2156");
}
