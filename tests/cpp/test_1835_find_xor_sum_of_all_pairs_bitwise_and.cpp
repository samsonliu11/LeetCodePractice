#include "test_util.h"

#include "../../C++/1835-find-xor-sum-of-all-pairs-bitwise-and.cpp"

int main() {
    const auto solve = [](vector<int> arr1, vector<int> arr2) {
        return Solution().getXORSum(arr1, arr2);
    };
    CHECK_EQ(solve({1, 2, 3}, {6, 5}), 0);
    CHECK_EQ(solve({12}, {4}), 4);
    for (int round = 0; round < 2000; ++round) {
        const auto a = test::rand_ints(test::rand_int(1, 8), 0, 1000000000);
        const auto b = test::rand_ints(test::rand_int(1, 8), 0, 1000000000);
        int expected = 0;
        for (int x : a) {
            for (int y : b) expected ^= x & y;
        }
        CHECK_EQ(solve(a, b), expected);
    }
    return test::finish("1835");
}
