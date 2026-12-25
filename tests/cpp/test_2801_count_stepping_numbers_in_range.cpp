#include "test_util.h"

#include "../../C++/2801-count-stepping-numbers-in-range.cpp"

static int solve(string low, string high) {
    return Solution().countSteppingNumbers(low, high);
}

int main() {
    CHECK_EQ(solve("1", "11"), 10);
    CHECK_EQ(solve("90", "101"), 2);
    vector<int> sum(20001);
    for (int x = 1; x <= 20000; ++x) {
        const string s = to_string(x);
        bool good = true;
        for (size_t i = 1; i < s.size(); ++i) good = good && abs(s[i] - s[i - 1]) == 1;
        sum[x] = sum[x - 1] + good;
    }
    for (int round = 0; round < 3000; ++round) {
        const int high = test::rand_int(1, 20000), low = test::rand_int(1, high);
        CHECK_EQ(solve(to_string(low), to_string(high)), sum[high] - sum[low - 1]);
    }
    CHECK(solve("1", string(99, '9')) > 0);
    return test::finish("2801");
}
