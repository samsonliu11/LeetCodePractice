// Time: O(n log n)
// Space: O(n)
// Topic: Suffix Automaton, String, Graph
class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        const int n = nums.size();
        struct State {
            map<int, int> next;
            int link = -1, length = 0;
            // Whether its subarrays also occur somewhere else.
            bool repeated = false;
        };
        vector<State> states(1);
        states.reserve(2 * n + 1);
        int last = 0;
        for (const int x : nums) {
            const int fresh = states.size();
            states.emplace_back();
            states[fresh].length = states[last].length + 1;
            int at = last;
            while (at >= 0 && states[at].next.emplace(x, fresh).second) at = states[at].link;
            int link = 0;
            if (at >= 0) {
                link = states[at].next[x];
                if (states[link].length != states[at].length + 1) {
                    // Split off the shorter suffixes, which now have one more occurrence.
                    const int longer = link;
                    link = states.size();
                    states.push_back(states[longer]);
                    states[link].length = states[at].length + 1;
                    states[longer].link = link;
                    for (; at >= 0 && states[at].next[x] == longer; at = states[at].link) states[at].next[x] = link;
                }
            }
            states[link].repeated = true;
            states[fresh].link = link;
            last = fresh;
        }
        int best = n;
        for (const auto& state : states) {
            if (state.link >= 0 && !state.repeated) best = min(best, states[state.link].length + 1);
        }
        return best;
    }
};
