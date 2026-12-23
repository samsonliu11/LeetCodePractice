// Time: O(2^m * n) for m skills and n people
// Space: O(2^m)
// Topic: Dynamic Programming, Bitmask
class Solution {
public:
    vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
        unordered_map<string, int> skillId;
        for (const string& skill : req_skills) skillId.emplace(skill, static_cast<int>(skillId.size()));
        vector<int> skills(people.size(), 0);
        for (size_t person = 0; person < people.size(); ++person) {
            for (const string& skill : people[person]) skills[person] |= 1 << skillId.at(skill);
        }

        const int full = (1 << req_skills.size()) - 1;
        vector<int> size(full + 1, INT_MAX);
        vector<uint64_t> team(full + 1, 0);
        size[0] = 0;
        for (int covered = 0; covered < full; ++covered) {
            if (size[covered] == INT_MAX) continue;
            // Someone must supply the lowest missing skill, so only those people are tried.
            const int needed = ~covered & (covered + 1);
            for (size_t person = 0; person < people.size(); ++person) {
                if (!(skills[person] & needed)) continue;
                const int next = covered | skills[person];
                if (size[covered] + 1 < size[next]) {
                    size[next] = size[covered] + 1;
                    team[next] = team[covered] | (uint64_t{1} << person);
                }
            }
        }

        vector<int> members;
        for (size_t person = 0; person < people.size(); ++person) {
            if (team[full] >> person & 1) members.push_back(static_cast<int>(person));
        }
        return members;
    }
};
