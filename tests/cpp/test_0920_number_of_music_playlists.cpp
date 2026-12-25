#include "test_util.h"

#include "../../C++/0920-number-of-music-playlists.cpp"

static int brute(int n, int goal, int k, vector<int>& played) {
    if (static_cast<int>(played.size()) == goal) {
        return static_cast<int>(set<int>(played.begin(), played.end()).size()) == n;
    }
    int ways = 0;
    for (int song = 0; song < n; ++song) {
        const auto recent = played.end() - min<int>(k, played.size());
        if (find(recent, played.end(), song) != played.end()) continue;
        played.push_back(song);
        ways += brute(n, goal, k, played);
        played.pop_back();
    }
    return ways;
}

int main() {
    const auto solve = [](int n, int goal, int k) {
        return Solution().numMusicPlaylists(n, goal, k);
    };
    CHECK_EQ(solve(3, 3, 1), 6);
    CHECK_EQ(solve(2, 3, 0), 6);
    CHECK_EQ(solve(2, 3, 1), 2);
    for (int goal = 1; goal <= 6; ++goal) {
        for (int n = 1; n <= goal; ++n) {
            for (int k = 0; k < n; ++k) {
                vector<int> played;
                CHECK_EQ(solve(n, goal, k), brute(n, goal, k, played));
            }
        }
    }
    CHECK(solve(100, 100, 99) == solve(100, 100, 0));
    return test::finish("0920");
}
