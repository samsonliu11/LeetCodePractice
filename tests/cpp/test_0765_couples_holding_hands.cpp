#include "test_util.h"

#include "../../C++/0765-couples-holding-hands.cpp"

static int solve(vector<int> row) {
    return Solution().minSwapsCouples(row);
}

static int brute(const vector<int>& row) {
    const auto paired = [](const vector<int>& seats) {
        for (size_t i = 0; i < seats.size(); i += 2) {
            if (seats[i] / 2 != seats[i + 1] / 2) return false;
        }
        return true;
    };
    set<vector<int>> seen{row}, layer{row};
    for (int swaps = 0;; ++swaps) {
        set<vector<int>> next;
        for (vector<int> seats : layer) {
            if (paired(seats)) return swaps;
            for (size_t i = 0; i < seats.size(); ++i) {
                for (size_t j = i + 1; j < seats.size(); ++j) {
                    swap(seats[i], seats[j]);
                    if (seen.insert(seats).second) next.insert(seats);
                    swap(seats[i], seats[j]);
                }
            }
        }
        layer.swap(next);
    }
}

int main() {
    CHECK_EQ(solve({0, 2, 1, 3}), 1);
    CHECK_EQ(solve({3, 2, 0, 1}), 0);
    for (int round = 0; round < 40; ++round) {
        vector<int> row(2 * test::rand_int(2, 3));
        iota(row.begin(), row.end(), 0);
        shuffle(row.begin(), row.end(), test::rng());
        CHECK_EQ(solve(row), brute(row));
    }
    vector<int> ring(60);
    for (int i = 0; i < 60; ++i) ring[i] = (i + 1) % 60;
    CHECK_EQ(solve(ring), 29);
    return test::finish("765");
}
