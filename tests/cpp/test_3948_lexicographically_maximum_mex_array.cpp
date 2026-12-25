#include "test_util.h"

#include "../../C++/3948-lexicographically-maximum-mex-array.cpp"

static vector<int> solve(vector<int> nums) {
    return Solution().maximumMEX(nums);
}

int main() {
    CHECK_EQ(solve({0, 1, 0}), (vector<int>{2, 1}));
    CHECK_EQ(solve({1, 0, 2}), (vector<int>{3}));
    CHECK_EQ(solve({3, 1}), (vector<int>{0, 0}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 10);
        const auto nums = test::rand_ints(n, 0, round % 5 ? 3 : 20);
        vector<int> expected;
        for (int cuts = 0; cuts < 1 << (n - 1); ++cuts) {
            vector<int> result;
            set<int> piece;
            for (int i = 0; i < n; ++i) {
                piece.insert(nums[i]);
                if (i + 1 < n && !(cuts >> i & 1)) continue;
                int mex = 0;
                while (piece.count(mex)) ++mex;
                result.push_back(mex);
                piece.clear();
            }
            expected = max(expected, result);
        }
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("3948");
}
