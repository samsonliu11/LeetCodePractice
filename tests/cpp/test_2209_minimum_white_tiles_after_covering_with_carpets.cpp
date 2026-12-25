#include "test_util.h"

#include "../../C++/2209-minimum-white-tiles-after-covering-with-carpets.cpp"

static int solve(string floor, int numCarpets, int carpetLen) {
    return Solution().minimumWhiteTiles(floor, numCarpets, carpetLen);
}

static int brute(string floor, int carpets, int length) {
    int best = static_cast<int>(count(floor.begin(), floor.end(), '1'));
    if (!carpets) return best;
    for (size_t i = 0; i < floor.size(); ++i) {
        string next = floor;
        for (size_t j = i; j < min(floor.size(), i + static_cast<size_t>(length)); ++j) next[j] = '0';
        best = min(best, brute(next, carpets - 1, length));
    }
    return best;
}

int main() {
    CHECK_EQ(solve("10110101", 2, 2), 2);
    CHECK_EQ(solve("11111", 2, 3), 0);
    for (int round = 0; round < 1000; ++round) {
        const string floor = test::rand_string(test::rand_int(1, 9), "01");
        const int carpets = test::rand_int(1, 3), length = test::rand_int(1, static_cast<int>(floor.size()));
        CHECK_EQ(solve(floor, carpets, length), brute(floor, carpets, length));
    }
    CHECK_EQ(solve(string(1000, '1'), 999, 1), 1);
    return test::finish("2209");
}
