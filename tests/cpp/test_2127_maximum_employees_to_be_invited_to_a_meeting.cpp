#include "test_util.h"

#include "../../C++/2127-maximum-employees-to-be-invited-to-a-meeting.cpp"

// Tries every seating order of every subset.
static int brute(const vector<int>& favorite) {
    const int n = favorite.size();
    int best = 0;
    for (int mask = 1; mask < 1 << n; ++mask) {
        vector<int> seats;
        for (int i = 0; i < n; ++i) {
            if (mask >> i & 1) seats.push_back(i);
        }
        const int k = seats.size();
        if (k <= best) continue;
        do {
            bool happy = true;
            for (int i = 0; i < k && happy; ++i) {
                const int wish = favorite[seats[i]];
                happy = wish == seats[(i + 1) % k] || wish == seats[(i + k - 1) % k];
            }
            if (happy) {
                best = k;
                break;
            }
        } while (next_permutation(seats.begin() + 1, seats.end()));
    }
    return best;
}

static vector<int> random_favorites(int n) {
    vector<int> favorite(n);
    for (int i = 0; i < n; ++i) favorite[i] = (i + test::rand_int(1, n - 1)) % n;
    return favorite;
}

int main() {
    const auto solve = [](vector<int> favorite) { return Solution().maximumInvitations(favorite); };
    CHECK_EQ(solve({2, 2, 1, 2}), 3);
    CHECK_EQ(solve({1, 2, 0}), 3);
    CHECK_EQ(solve({3, 0, 1, 4, 1}), 4);
    for (int round = 0; round < 1200; ++round) {
        const auto favorite = random_favorites(test::rand_int(2, 7));
        CHECK_EQ(solve(favorite), brute(favorite));
    }
    const int n = 100000;
    vector<int> cycle(n), path(n);
    for (int i = 0; i < n; ++i) {
        cycle[i] = (i + 1) % n;
        path[i] = max(i - 1, 0);
    }
    path[0] = 1;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(cycle), n);
        CHECK_EQ(solve(path), n);
        CHECK(solve(random_favorites(n)) >= 2);
    }), 200);
    return test::finish("2127");
}
