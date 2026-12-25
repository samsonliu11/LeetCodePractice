#include "test_util.h"

#include "../../C++/1298-maximum-candies-you-can-get-from-boxes.cpp"

static int brute(vector<int> status, const vector<int>& candies, const vector<vector<int>>& keys,
                 const vector<vector<int>>& contained, const vector<int>& initial) {
    set<int> owned(initial.begin(), initial.end()), opened;
    for (bool changed = true; changed;) {
        changed = false;
        for (int box : set<int>(owned)) {
            if (!status[box] || !opened.insert(box).second) continue;
            changed = true;
            for (int key : keys[box]) status[key] = 1;
            owned.insert(contained[box].begin(), contained[box].end());
        }
    }
    int total = 0;
    for (int box : opened) total += candies[box];
    return total;
}

int main() {
    const auto solve = [](vector<int> status, vector<int> candies, vector<vector<int>> keys, vector<vector<int>> containedBoxes, vector<int> initialBoxes) {
        return Solution().maxCandies(status, candies, keys, containedBoxes, initialBoxes);
    };
    CHECK_EQ(solve({1, 0, 1, 0}, {7, 5, 4, 100}, {{}, {}, {1}, {}}, {{1, 2}, {3}, {}, {}}, {0}),
             16);
    CHECK_EQ(solve({1, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 1, 1}, {{1, 2, 3, 4, 5}, {}, {}, {}, {}, {}}, {{1, 2, 3, 4, 5}, {}, {}, {}, {}, {}}, {0}),
             6);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 8);
        vector<vector<int>> keys(n), contained(n);
        vector<int> initial;
        for (int box = 0; box < n; ++box) {
            // Every box starts in the hand, in one other box, or nowhere.
            const int place = test::rand_int(-1, n);
            if (place == n || n == 1) initial.push_back(box);
            else if (place >= 0 && place != box) contained[place].push_back(box);
            for (int key = 0; key < n; ++key) {
                if (test::rand_int(0, 4) == 0) keys[box].push_back(key);
            }
        }
        const auto status = test::rand_ints(n, 0, 1), candies = test::rand_ints(n, 1, 50);
        CHECK_EQ(solve(status, candies, keys, contained, initial),
                 brute(status, candies, keys, contained, initial));
    }
    CHECK_EQ(solve({1}, {5}, {{}}, {{}}, {}), 0);
    return test::finish("1298");
}
