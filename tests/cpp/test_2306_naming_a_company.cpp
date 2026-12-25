#include "test_util.h"

#include "../../C++/2306-naming-a-company.cpp"

static long long solve(vector<string> ideas) {
    return Solution().distinctNames(ideas);
}

int main() {
    CHECK_EQ(solve({"coffee", "donuts", "time", "toffee"}), 6LL);
    CHECK_EQ(solve({"lack", "back"}), 0LL);
    for (int round = 0; round < 800; ++round) {
        set<string> names;
        const int size = test::rand_int(2, 14);
        while (static_cast<int>(names.size()) < size) names.insert(test::rand_string(test::rand_int(1, 3), "abc"));
        long long expected = 0;
        for (const auto& a : names) {
            for (const auto& b : names) {
                expected += !names.count(b[0] + a.substr(1)) && !names.count(a[0] + b.substr(1));
            }
        }
        CHECK_EQ(solve({names.begin(), names.end()}), expected);
    }
    return test::finish("2306");
}
