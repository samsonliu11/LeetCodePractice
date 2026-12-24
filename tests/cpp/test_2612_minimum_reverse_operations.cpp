#include "test_util.h"

#include "../../C++/2612-minimum-reverse-operations.cpp"

static vector<int> brute(int n, int p, const vector<int>& banned, int k) {
    vector<int> steps(n, -1);
    queue<int> pending({p});
    steps[p] = 0;
    while (!pending.empty()) {
        const int at = pending.front();
        pending.pop();
        for (int start = 0; start + k <= n; ++start) {
            vector<int> arr(n);
            arr[at] = 1;
            reverse(arr.begin() + start, arr.begin() + start + k);
            const int to = find(arr.begin(), arr.end(), 1) - arr.begin();
            if (steps[to] >= 0 || count(banned.begin(), banned.end(), to)) continue;
            steps[to] = steps[at] + 1;
            pending.push(to);
        }
    }
    return steps;
}

int main() {
    const auto solve = [](int n, int p, vector<int> banned, int k) {
        return Solution().minReverseOperations(n, p, banned, k);
    };
    CHECK_EQ(solve(4, 0, {1, 2}, 4), (vector<int>{0, -1, -1, 1}));
    CHECK_EQ(solve(5, 0, {2, 4}, 3), (vector<int>{0, -1, -1, -1, -1}));
    CHECK_EQ(solve(4, 2, {0, 1, 3}, 1), (vector<int>{-1, -1, 0, -1}));
    CHECK_EQ(solve(1, 0, {}, 1), (vector<int>{0}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 12), p = test::rand_int(0, n - 1), k = test::rand_int(1, n);
        const int percent = test::rand_int(0, 60);
        vector<int> banned;
        for (int i = 0; i < n; ++i)
            if (i != p && test::rand_int(1, 100) <= percent) banned.push_back(i);
        CHECK_EQ(solve(n, p, banned, k), brute(n, p, banned, k));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        for (int k : {2, 3, 4, 50000, 99999}) solve(100000, 50000, {}, k);
    }), 200);
    return test::finish("2612");
}
