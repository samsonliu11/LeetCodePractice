#include "test_util.h"

#include "../../C++/2532-time-to-cross-a-bridge.cpp"

// Minute-by-minute simulation with explicit worker states.
static int brute(int n, const vector<vector<int>>& time) {
    enum State { kLeft, kGoing, kPicking, kRight, kReturning, kPutting };
    const int k = time.size();
    vector<State> state(k, kLeft);
    vector<int> until(k);
    int toSend = n, toReturn = n, bridgeFree = 0;
    for (int now = 0;; ++now) {
        for (int i = 0; i < k; ++i) {
            if (until[i] != now) continue;
            if (state[i] == kReturning) {
                if (--toReturn == 0) return now;
                state[i] = kPutting;
                until[i] = now + time[i][3];
            } else if (state[i] == kGoing) {
                state[i] = kPicking;
                until[i] = now + time[i][1];
            } else if (state[i] == kPicking) {
                state[i] = kRight;
            } else if (state[i] == kPutting) {
                state[i] = kLeft;
            }
        }
        if (bridgeFree > now) continue;
        const auto slowest = [&](State wanted) {
            int pick = -1;
            for (int i = 0; i < k; ++i)
                if (state[i] == wanted && (pick < 0 || time[i][0] + time[i][2] >= time[pick][0] + time[pick][2])) pick = i;
            return pick;
        };
        if (const int r = slowest(kRight); r >= 0) {
            state[r] = kReturning;
            until[r] = bridgeFree = now + time[r][2];
        } else if (const int l = slowest(kLeft); l >= 0 && toSend > 0) {
            --toSend;
            state[l] = kGoing;
            until[l] = bridgeFree = now + time[l][0];
        }
    }
}

int main() {
    const auto solve = [](int n, vector<vector<int>> time) {
        return Solution().findCrossingTime(n, time.size(), time);
    };
    CHECK_EQ(solve(1, {{1, 1, 2, 1}, {1, 1, 3, 1}, {1, 1, 4, 1}}), 6);
    CHECK_EQ(solve(3, {{1, 5, 1, 8}, {10, 10, 10, 10}}), 37);
    for (int round = 0; round < 3000; ++round) {
        const auto time = test::rand_grid(test::rand_int(1, 5), 4, 1, round % 2 ? 4 : 12);
        const int n = test::rand_int(1, 7);
        CHECK_EQ(solve(n, time), brute(n, time));
    }
    const auto large = test::rand_grid(10000, 4, 1, 1000);
    CHECK_FAST(test::elapsed_ms([&] { solve(10000, large); }), 200);
    CHECK_EQ(solve(10000, {{1000, 1000, 1000, 1000}}), 39999000);
    return test::finish("2532");
}
