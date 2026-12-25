#include "test_util.h"

#include "../../C++/1944-number-of-visible-people-in-a-queue.cpp"

static vector<int> brute(const vector<int>& heights) {
    vector<int> answer(heights.size());
    for (size_t i = 0; i < heights.size(); ++i) {
        for (size_t j = i + 1; j < heights.size(); ++j) {
            bool sees = true;
            for (size_t k = i + 1; k < j; ++k) sees = sees && heights[k] < min(heights[i], heights[j]);
            answer[i] += sees;
        }
    }
    return answer;
}

int main() {
    const auto solve = [](vector<int> heights) { return Solution().canSeePersonsCount(heights); };
    CHECK_EQ(solve({10, 6, 8, 5, 11, 9}), (vector<int>{3, 1, 2, 1, 1, 0}));
    CHECK_EQ(solve({5, 1, 2, 3, 10}), (vector<int>{4, 1, 1, 1, 0}));
    for (int round = 0; round < 3000; ++round) {
        vector<int> heights(test::rand_int(1, 10));
        iota(heights.begin(), heights.end(), 1);
        shuffle(heights.begin(), heights.end(), test::rng());
        CHECK_EQ(solve(heights), brute(heights));
    }
    vector<int> heights(100000);
    iota(heights.begin(), heights.end(), 1);
    swap(heights.front(), heights.back());
    CHECK_FAST(test::elapsed_ms([&] {
        const auto answer = solve(heights);
        CHECK_EQ(answer[0], 99998);  // all but the lowest, who stands behind everyone
        CHECK_EQ(answer[99999], 0);
    }), 50);
    return test::finish("1944");
}
