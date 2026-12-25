#include "test_util.h"

#include "../../C++/2478-number-of-beautiful-partitions.cpp"

static int solve(string s, int k, int minLength) {
    return Solution().beautifulPartitions(s, k, minLength);
}

static int brute(const string& s, int k, int least) {
    const string primes = "2357";
    if (s.empty() || !k) return s.empty() && !k;
    int total = 0;
    for (size_t size = static_cast<size_t>(least); size <= s.size(); ++size) {
        if (primes.find(s[0]) != string::npos && primes.find(s[size - 1]) == string::npos) total += brute(s.substr(size), k - 1, least);
    }
    return total;
}

int main() {
    CHECK_EQ(solve("23542185131", 3, 2), 3);
    CHECK_EQ(solve("23542185131", 3, 3), 1);
    CHECK_EQ(solve("3312958", 3, 1), 1);
    for (int round = 0; round < 1500; ++round) {
        const string s = test::rand_string(test::rand_int(1, 14), "2468");
        const int k = test::rand_int(1, min<int>(4, static_cast<int>(s.size()))), least = test::rand_int(1, min<int>(3, static_cast<int>(s.size())));
        CHECK_EQ(solve(s, k, least), brute(s, k, least));
    }
    return test::finish("2478");
}
