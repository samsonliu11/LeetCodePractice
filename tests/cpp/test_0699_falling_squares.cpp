#include "test_util.h"

#include "../../C++/0699-falling-squares.cpp"

static vector<int> brute(const vector<vector<int>>& positions) {
    vector<int> tops, answer;
    for (size_t i = 0; i < positions.size(); ++i) {
        int base = 0;
        for (size_t j = 0; j < i; ++j)
            if (positions[j][0] < positions[i][0] + positions[i][1] && positions[i][0] < positions[j][0] + positions[j][1])
                base = max(base, tops[j]);
        tops.push_back(base + positions[i][1]);
        answer.push_back(*max_element(tops.begin(), tops.end()));
    }
    return answer;
}

int main() {
    const auto solve = [](vector<vector<int>> positions) { return Solution().fallingSquares(positions); };
    CHECK_EQ(solve({{1, 2}, {2, 3}, {6, 1}}), (vector<int>{2, 5, 5}));
    CHECK_EQ(solve({{100, 100}, {200, 100}}), (vector<int>{100, 100}));
    CHECK_EQ(solve({{100000000, 1000000}}), (vector<int>{1000000}));
    for (int round = 0; round < 1500; ++round) {
        const auto positions = test::rand_grid(test::rand_int(1, 30), 2, 1, round % 2 ? 12 : 60);
        CHECK_EQ(solve(positions), brute(positions));
    }
    const vector<vector<int>> stacked(1000, {5, 1000000});
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(stacked).back() + 0, 1000000000); }), 20);
    return test::finish("0699");
}
