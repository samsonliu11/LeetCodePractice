#include "test_util.h"

#include "../../C++/1449-form-largest-integer-with-digits-that-add-up-to-target.cpp"

static void extend(const vector<int>& cost, int left, const string& number, string& best) {
    if (left == 0 && !number.empty()) {
        if (best == "0" || number.size() > best.size() || (number.size() == best.size() && number > best)) {
            best = number;
        }
    }
    for (int digit = 1; digit <= 9; ++digit) {
        if (cost[digit - 1] <= left) {
            extend(cost, left - cost[digit - 1], number + static_cast<char>('0' + digit), best);
        }
    }
}

int main() {
    const auto solve = [](vector<int> cost, int target) {
        return Solution().largestNumber(cost, target);
    };
    CHECK_EQ(solve({4, 3, 2, 5, 6, 7, 2, 5, 5}, 9), string("7772"));
    CHECK_EQ(solve({7, 6, 5, 5, 5, 6, 8, 7, 8}, 12), string("85"));
    CHECK_EQ(solve({2, 4, 6, 2, 4, 6, 4, 4, 4}, 5), string("0"));
    for (int round = 0; round < 500; ++round) {
        const auto cost = test::rand_ints(9, 3, 14);
        const int target = test::rand_int(1, 15);
        string best = "0";
        extend(cost, target, "", best);
        CHECK_EQ(solve(cost, target), best);
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve({1, 1, 1, 1, 1, 1, 1, 1, 1}, 5000), string(5000, '9'));
        CHECK_EQ(solve({2, 2, 2, 2, 2, 2, 2, 2, 2}, 4999), "0");
    }), 50);
    return test::finish("1449");
}
