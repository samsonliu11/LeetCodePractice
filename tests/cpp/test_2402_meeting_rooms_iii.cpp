#include "test_util.h"

#include "../../C++/2402-meeting-rooms-iii.cpp"

static int brute(int n, vector<vector<int>> meetings) {
    sort(meetings.begin(), meetings.end());
    vector<long long> freeAt(n, 0);
    vector<int> held(n, 0);
    for (const auto& meeting : meetings) {
        int room = -1;
        for (int i = 0; i < n && room < 0; ++i) {
            if (freeAt[i] <= meeting[0]) room = i;
        }
        if (room < 0) room = static_cast<int>(min_element(freeAt.begin(), freeAt.end()) - freeAt.begin());
        freeAt[room] = max<long long>(freeAt[room], meeting[0]) + meeting[1] - meeting[0];
        ++held[room];
    }
    return static_cast<int>(max_element(held.begin(), held.end()) - held.begin());
}

static int solve(int n, vector<vector<int>> meetings) { return Solution().mostBooked(n, meetings); }

int main() {
    CHECK_EQ(solve(2, {{0, 10}, {1, 5}, {2, 7}, {3, 4}}), 0);
    CHECK_EQ(solve(3, {{1, 20}, {2, 10}, {3, 5}, {4, 9}, {6, 8}}), 1);
    CHECK_EQ(solve(1, {{0, 1}}), 0);
    vector<int> starts(20);
    iota(starts.begin(), starts.end(), 0);
    for (int round = 0; round < 3000; ++round) {
        shuffle(starts.begin(), starts.end(), test::rng());
        vector<vector<int>> meetings(test::rand_int(1, 12));
        for (size_t i = 0; i < meetings.size(); ++i) {
            meetings[i] = {starts[i], starts[i] + test::rand_int(1, 10)};
        }
        const int n = test::rand_int(1, 5);
        CHECK_EQ(solve(n, meetings), brute(n, meetings));
    }
    // Delays accumulate past 32 bits: about 10^5 meetings of about 4 * 10^5 each.
    vector<vector<int>> large;
    for (int start = 0; start < 100000; ++start) large.push_back({start, 500000});
    CHECK_EQ(solve(1, large), 0);
    int actual = -1;
    const double ms = test::elapsed_ms([&] { actual = solve(100, large); });
    CHECK_EQ(actual, brute(100, large));
    CHECK_FAST(ms, 1000);
    return test::finish("2402");
}
