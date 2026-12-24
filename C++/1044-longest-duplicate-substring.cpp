// Time: O(n * A) for alphabet size A
// Space: O(n * A)
// Topic: String, Suffix Automaton
class Solution {
public:
    string longestDupSubstring(string s) {
        struct State {
            int length = 0, link = -1;
            array<int, 26> next{};
        };
        vector<State> states(1);
        states.reserve(2 * s.size());
        int last = 0;
        for (char letter : s) {
            const int c = letter - 'a', current = states.size();
            states.emplace_back();
            states[current].length = states[last].length + 1;
            int p = last;
            for (; p >= 0 && !states[p].next[c]; p = states[p].link) states[p].next[c] = current;
            if (p < 0) {
                states[current].link = 0;
            } else if (const int q = states[p].next[c]; states[q].length == states[p].length + 1) {
                states[current].link = q;
            } else {
                // Split q so the shorter substrings can own an additional end position.
                const int clone = states.size();
                states.push_back(State(states[q]));
                states[clone].length = states[p].length + 1;
                for (; p >= 0 && states[p].next[c] == q; p = states[p].link) states[p].next[c] = clone;
                states[q].link = states[current].link = clone;
            }
            last = current;
        }

        // A suffix-link target ends in strictly more places than its source, hence at least twice.
        int length = 0, end = 0;
        for (size_t i = 0, node = 0; i < s.size(); ++i) {
            node = states[node].next[s[i] - 'a'];
            const int repeated = states[states[node].link].length;
            if (repeated > length) {
                length = repeated;
                end = i + 1;
            }
        }
        return s.substr(end - length, length);
    }
};
