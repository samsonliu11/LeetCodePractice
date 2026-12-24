#include "test_util.h"

#include "../../C++/2092-find-all-people-with-secret.cpp"

static vector<int> brute(int n, const vector<vector<int>>& meetings, int first) {
    vector<char> knows(n);
    knows[0] = knows[first] = true;
    for (int time = 1; time <= 100; ++time)
        for (size_t pass = 0; pass <= meetings.size(); ++pass)
            for (const auto& m : meetings)
                if (m[2] == time && (knows[m[0]] || knows[m[1]])) knows[m[0]] = knows[m[1]] = true;
    vector<int> people;
    for (int i = 0; i < n; ++i)
        if (knows[i]) people.push_back(i);
    return people;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> meetings, int first) {
        auto people = Solution().findAllPeople(n, meetings, first);
        sort(people.begin(), people.end());
        return people;
    };
    CHECK_EQ(solve(6, {{1, 2, 5}, {2, 3, 8}, {1, 5, 10}}, 1), (vector<int>{0, 1, 2, 3, 5}));
    CHECK_EQ(solve(4, {{3, 1, 3}, {1, 2, 2}, {0, 3, 3}}, 3), (vector<int>{0, 1, 3}));
    CHECK_EQ(solve(5, {{3, 4, 2}, {1, 2, 1}, {2, 3, 1}}, 1), (vector<int>{0, 1, 2, 3, 4}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 9), times = test::rand_int(1, 6);
        vector<vector<int>> meetings;
        for (int i = test::rand_int(1, 14); i > 0; --i) {
            const int a = test::rand_int(0, n - 1);
            meetings.push_back({a, (a + test::rand_int(1, n - 1)) % n, test::rand_int(1, times)});
        }
        const int first = test::rand_int(1, n - 1);
        CHECK_EQ(solve(n, meetings, first), brute(n, meetings, first));
    }
    constexpr int kSize = 100000;
    vector<vector<int>> same, uninformed;
    for (int i = kSize - 1; i > 0; --i) {
        same.push_back({i, i - 1, 1});
        uninformed.push_back({max(2, i), max(2, i) == 2 ? 3 : i - 1, 1 + i % 7});
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(kSize, same, 1).size(), size_t{kSize});
        CHECK_EQ(solve(kSize, uninformed, 1).size(), size_t{2});
    }), 400);
    return test::finish("2092");
}
