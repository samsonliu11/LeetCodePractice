#include "test_util.h"
#include "../../C++/0179-largest-number.cpp"

static string brute(vector<int> nums) {
    sort(nums.begin(), nums.end());
    string best;
    do {
        string s;
        for (int x : nums) s += to_string(x);
        if (s > best) best = s;
    } while (next_permutation(nums.begin(), nums.end()));
    const size_t nz = best.find_first_not_of('0');
    return nz == string::npos ? "0" : best.substr(nz);
}

static string run(vector<int> nums) { return Solution().largestNumber(nums); }

int main() {
    CHECK_EQ(run({10, 2}), string("210"));
    CHECK_EQ(run({3, 30, 34, 5, 9}), string("9534330"));

    CHECK_EQ(run({0}), string("0"));
    CHECK_EQ(run({0, 0, 0}), string("0"));
    CHECK_EQ(run({0, 1}), string("10"));
    CHECK_EQ(run({1000000000, 999999999}), string("9999999991000000000"));
    CHECK_EQ(run({121, 12}), string("12121"));
    CHECK_EQ(run({824, 8247}), string("8248247"));

    const int ranges[] = {1, 12, 200, 1000000000};
    for (int iter = 0; iter < 3000; ++iter) {
        vector<int> nums(test::rand_int(1, 6));
        for (int& x : nums) x = test::rand_int(0, ranges[iter % 4]);
        CHECK_EQ(run(nums), brute(nums));
    }

    vector<int> big(100);
    for (int& x : big) x = test::rand_int(0, 1000000000);
    string out;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 2000; ++rep) out = run(big);
    });
    CHECK(out.size() >= 100);
    CHECK_FAST(ms, 2000.0);

    return test::finish("0179");
}
