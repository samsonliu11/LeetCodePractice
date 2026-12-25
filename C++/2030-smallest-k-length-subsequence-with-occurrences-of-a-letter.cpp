// Time: O(n)
// Space: O(k)
// Topic: Stack, Greedy, String
class Solution {
public:
    string smallestSubsequence(string s, int k, char letter, int repetition) {
        const int n = s.size();
        int ahead = count(s.begin(), s.end(), letter), owed = repetition;
        string chosen;
        for (int i = 0; i < n; ++i) {
            const char c = s[i];
            // Drop a larger character if length and required letters can still be reached.
            while (!chosen.empty() && chosen.back() > c && static_cast<int>(chosen.size()) + n - i > k &&
                   (chosen.back() != letter || ahead > owed)) {
                owed += chosen.back() == letter;
                chosen.pop_back();
            }
            const int room = k - static_cast<int>(chosen.size());
            if (room > 0 && (c == letter || room > owed)) {
                chosen += c;
                owed -= c == letter;
            }
            ahead -= c == letter;
        }
        return chosen;
    }
};
