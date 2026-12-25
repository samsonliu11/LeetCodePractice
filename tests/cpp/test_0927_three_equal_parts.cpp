#include "test_util.h"

#include "../../C++/0927-three-equal-parts.cpp"

static string value(const vector<int>& arr, int from, int to) {
    string bits;
    for (int i = from; i < to; ++i) {
        if (arr[i] || !bits.empty()) bits += static_cast<char>('0' + arr[i]);
    }
    return bits;
}

static bool splits(const vector<int>& arr, int i, int j) {
    const int n = static_cast<int>(arr.size());
    if (i < 0 || i + 1 >= j || j >= n) return false;
    const string first = value(arr, 0, i + 1);
    return first == value(arr, i + 1, j) && first == value(arr, j, n);
}

// Any valid split is accepted, and a refusal must be justified.
static bool correct(const vector<int>& arr) {
    const auto result = Solution().threeEqualParts(*make_unique<vector<int>>(arr));
    if (result != vector<int>{-1, -1}) return result.size() == 2 && splits(arr, result[0], result[1]);
    for (int j = 0; j < static_cast<int>(arr.size()); ++j) {
        for (int i = 0; i < j; ++i) {
            if (splits(arr, i, j)) return false;
        }
    }
    return true;
}

int main() {
    for (const vector<int>& arr : {vector<int>{1, 0, 1, 0, 1}, {1, 1, 0, 1, 1}, {1, 1, 0, 0, 1}}) {
        CHECK(correct(arr));
    }
    for (int n = 3; n <= 11; ++n) {
        for (int mask = 0; mask < 1 << n; ++mask) {
            vector<int> arr(n);
            for (int i = 0; i < n; ++i) arr[i] = mask >> i & 1;
            CHECK(correct(arr));
        }
    }
    vector<int> part = test::rand_ints(9999, 0, 1), arr(2, 0);
    part[0] = 1;
    for (int copy = 0; copy < 3; ++copy) arr.insert(arr.end(), part.begin(), part.end());
    CHECK_FAST(test::elapsed_ms([&] {
        const auto result = Solution().threeEqualParts(arr);
        CHECK(splits(arr, result[0], result[1]));
    }), 20);
    return test::finish("0927");
}
