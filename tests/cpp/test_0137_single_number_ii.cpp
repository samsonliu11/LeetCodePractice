#include "test_util.h"

#include "../../C++/0137-single-number-ii.cpp"

int main() {
    const auto solve = [](vector<int> nums) { return Solution().singleNumber(nums); };
    CHECK_EQ(solve({2, 2, 3, 2}), 3);
    CHECK_EQ(solve({0, 1, 0, 1, 0, 1, 99}), 99);
    CHECK_EQ(solve({INT_MIN}), INT_MIN);
    CHECK_EQ(solve({INT_MAX, INT_MIN, INT_MAX, INT_MAX}), INT_MIN);
    for (int round = 0; round < 5000; ++round) {
        const int limit = round % 2 ? 10 : INT_MAX;
        const size_t distinct = round < 5 ? 10000 : test::rand_int(1, 7);
        set<int> values;
        while (values.size() < distinct) values.insert(test::rand_int(round < 5 ? INT_MIN : -limit, round < 5 ? INT_MAX : limit));
        vector<int> order(values.begin(), values.end());
        shuffle(order.begin(), order.end(), test::rng());
        vector<int> nums{order[0]};
        for (size_t i = 1; i < order.size(); ++i) nums.insert(nums.end(), 3, order[i]);
        shuffle(nums.begin(), nums.end(), test::rng());
        CHECK_EQ(solve(nums), order[0]);
    }
    return test::finish("0137");
}
