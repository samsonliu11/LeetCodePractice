#include "test_util.h"

#include "../../C++/0975-odd-even-jump.cpp"

static int brute(const vector<int>& arr) {
    const int n = arr.size();
    int good = 0;
    for (int start = 0; start < n; ++start) {
        int at = start;
        for (bool odd = true; at < n - 1; odd = !odd) {
            int to = -1;
            for (int j = at + 1; j < n; ++j) {
                if (odd ? arr[j] < arr[at] : arr[j] > arr[at]) continue;
                if (to < 0 || (odd ? arr[j] < arr[to] : arr[j] > arr[to])) to = j;
            }
            if (to < 0) break;
            at = to;
        }
        good += at == n - 1;
    }
    return good;
}

int main() {
    const auto solve = [](vector<int> arr) { return Solution().oddEvenJumps(arr); };
    CHECK_EQ(solve({10, 13, 12, 14, 15}), 2);
    CHECK_EQ(solve({2, 3, 1, 1, 4}), 3);
    CHECK_EQ(solve({5, 1, 3, 4, 2}), 3);
    for (int round = 0; round < 3000; ++round) {
        const auto arr = test::rand_ints(test::rand_int(1, 14), 0, 9);
        CHECK_EQ(solve(arr), brute(arr));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(20000, 5)), 20000);
        CHECK(solve(test::rand_ints(20000, 0, 99999)) >= 1);
    }), 200);
    return test::finish("0975");
}
