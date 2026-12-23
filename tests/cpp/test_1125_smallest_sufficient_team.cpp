#include "test_util.h"

#include "../../C++/1125-smallest-sufficient-team.cpp"

static bool covers(const vector<string>& skills, const vector<vector<string>>& people, const vector<int>& team) {
    set<string> held;
    for (int person : team) held.insert(people[person].begin(), people[person].end());
    return held.size() == skills.size();
}

static int brute(const vector<string>& skills, const vector<vector<string>>& people) {
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << people.size()); ++mask) {
        vector<int> team;
        for (int i = 0; i < static_cast<int>(people.size()); ++i) if (mask >> i & 1) team.push_back(i);
        if (static_cast<int>(team.size()) < best && covers(skills, people, team)) best = static_cast<int>(team.size());
    }
    return best;
}

static vector<string> random_subset(const vector<string>& skills, int percent) {
    vector<string> subset;
    for (const string& skill : skills) if (test::rand_int(1, 100) <= percent) subset.push_back(skill);
    return subset;
}

int main() {
    const auto solve = [](vector<string> skills, vector<vector<string>> people) {
        return Solution().smallestSufficientTeam(skills, people);
    };
    CHECK_EQ(solve({"java", "nodejs", "reactjs"}, {{"java"}, {"nodejs"}, {"nodejs", "reactjs"}}), (vector<int>{0, 2}));
    CHECK_EQ(solve({"algorithms", "math", "java", "reactjs", "csharp", "aws"},
                   {{"algorithms", "math", "java"}, {"algorithms", "math", "reactjs"}, {"java", "csharp", "aws"},
                    {"reactjs", "csharp"}, {"csharp", "math"}, {"aws", "java"}}),
             (vector<int>{1, 2}));
    vector<string> all;
    for (char c = 'a'; c < 'a' + 16; ++c) all.push_back(string(1, c));
    for (int round = 0; round < 500; ++round) {
        const vector<string> skills(all.begin(), all.begin() + test::rand_int(1, 6));
        vector<vector<string>> people(test::rand_int(1, 8));
        for (auto& person : people) person = random_subset(skills, 35);
        vector<int> everyone(people.size());
        iota(everyone.begin(), everyone.end(), 0);
        if (!covers(skills, people, everyone)) continue;
        const vector<int> team = solve(skills, people);
        CHECK(covers(skills, people, team));
        CHECK_EQ(static_cast<int>(team.size()), brute(skills, people));
    }
    vector<vector<string>> singles;
    for (int i = 0; i < 60; ++i) singles.push_back({all[i % 16]});
    // The last person index exercises the high bits of the team mask.
    singles[59] = all;
    CHECK_EQ(solve(all, singles), vector<int>{59});
    vector<vector<string>> large(60);
    for (auto& person : large) person = random_subset(all, 20);
    large[0] = {all.begin(), all.begin() + 8};
    large[1] = {all.begin() + 8, all.end()};
    const double ms = test::elapsed_ms([&] { CHECK(solve(all, large).size() == 2); });
    CHECK_FAST(ms, 500);
    return test::finish("1125");
}
