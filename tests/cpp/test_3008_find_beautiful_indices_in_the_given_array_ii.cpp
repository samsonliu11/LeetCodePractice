#include "test_util.h"

#include "../../C++/3008-find-beautiful-indices-in-the-given-array-ii.cpp"

static vector<int> solve(string s, string a, string b, int k) {
    return Solution().beautifulIndices(s, a, b, k);
}

int main() {
    CHECK_EQ(solve("isawsquirrelnearmysquirrelhouseohmy", "my", "squirrel", 15), (vector<int>{16, 33}));
    CHECK_EQ(solve("abcd", "a", "a", 4), (vector<int>{0}));
    for (int round = 0; round < 3000; ++round) {
        const string s = test::rand_string(test::rand_int(1, 25), "ab");
        const string a = test::rand_string(test::rand_int(1, 4), "ab"), b = test::rand_string(test::rand_int(1, 4), "ab");
        const int k = test::rand_int(1, static_cast<int>(s.size())), n = static_cast<int>(s.size());
        vector<int> expected;
        for (int i = 0; i < n; ++i) {
            if (s.compare(i, a.size(), a)) continue;
            for (int j = max(0, i - k); j < n && j <= i + k; ++j) {
                if (s.compare(j, b.size(), b)) continue;
                expected.push_back(i);
                break;
            }
        }
        CHECK_EQ(solve(s, a, b, k), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(string(500000, 'a'), string(250000, 'a'), string(250000, 'a'), 1).size() == 250001);
    }), 100);
    return test::finish("3008");
}
