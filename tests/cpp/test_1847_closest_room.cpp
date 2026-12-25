#include "test_util.h"

#include "../../C++/1847-closest-room.cpp"

static vector<int> brute(const vector<vector<int>>& rooms, const vector<vector<int>>& queries) {
    vector<int> answer;
    for (const auto& query : queries) {
        pair<int, int> best{INT_MAX, -1};
        for (const auto& room : rooms) {
            if (room[1] >= query[1]) best = min(best, {abs(room[0] - query[0]), room[0]});
        }
        answer.push_back(best.second);
    }
    return answer;
}

static vector<vector<int>> random_pairs(int count, int ids, int sizes, bool unique) {
    vector<vector<int>> items;
    set<int> used;
    while (static_cast<int>(items.size()) < count) {
        const int id = test::rand_int(1, ids);
        if (!used.insert(id).second && unique) continue;
        items.push_back({id, test::rand_int(1, sizes)});
    }
    return items;
}

int main() {
    const auto solve = [](vector<vector<int>> rooms, vector<vector<int>> queries) {
        return Solution().closestRoom(rooms, queries);
    };
    CHECK_EQ(solve({{2, 2}, {1, 2}, {3, 2}}, {{3, 1}, {3, 3}, {5, 2}}), (vector<int>{3, -1, 3}));
    CHECK_EQ(solve({{1, 4}, {2, 3}, {3, 5}, {4, 1}, {5, 2}}, {{2, 3}, {2, 4}, {2, 5}}),
             (vector<int>{2, 1, 3}));
    for (int round = 0; round < 1500; ++round) {
        const auto rooms = random_pairs(test::rand_int(1, 8), 20, 8, true);
        const auto queries = random_pairs(test::rand_int(1, 8), 22, 9, false);
        CHECK_EQ(solve(rooms, queries), brute(rooms, queries));
    }
    const auto rooms = random_pairs(100000, 10000000, 10000000, true);
    const auto queries = random_pairs(10000, 10000000, 10000000, false);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(rooms, queries).size(), size_t{10000}); }), 800);
    return test::finish("1847");
}
