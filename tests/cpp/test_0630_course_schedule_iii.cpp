#include "test_util.h"

#include "../../C++/0630-course-schedule-iii.cpp"

// Any feasible subset is feasible in deadline order.
static int brute(vector<vector<int>> courses) {
    sort(courses.begin(), courses.end(), [](const auto& a, const auto& b) { return a[1] < b[1]; });
    int best = 0;
    for (int mask = 0; mask < (1 << courses.size()); ++mask) {
        int day = 0, taken = 0;
        bool feasible = true;
        for (size_t i = 0; i < courses.size() && feasible; ++i) {
            if (!(mask >> i & 1)) continue;
            day += courses[i][0];
            ++taken;
            feasible = day <= courses[i][1];
        }
        if (feasible) best = max(best, taken);
    }
    return best;
}

static int solve(vector<vector<int>> courses) { return Solution().scheduleCourse(courses); }

int main() {
    CHECK_EQ(solve({{100, 200}, {200, 1300}, {1000, 1250}, {2000, 3200}}), 3);
    CHECK_EQ(solve({{1, 2}}), 1);
    CHECK_EQ(solve({{3, 2}, {4, 3}}), 0);
    for (int round = 0; round < 1500; ++round) {
        vector<vector<int>> courses(test::rand_int(1, 9));
        for (auto& course : courses) course = {test::rand_int(1, 8), test::rand_int(1, 25)};
        CHECK_EQ(solve(courses), brute(courses));
    }
    CHECK_EQ(solve(vector<vector<int>>(10000, {1, 10000})), 10000);
    return test::finish("0630");
}
