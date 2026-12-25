// Time: O(2^n * a) for alphabet size a
// Space: O(n + a)
// Topic: Backtracking, Bitmask
class Solution {
public:
    int maxScoreWords(vector<string>& words, vector<char>& letters, vector<int>& score) {
        array<int, 26> stock{};
        for (char letter : letters) ++stock[letter - 'a'];
        vector<array<int, 26>> need(words.size());
        vector<int> value(words.size());
        for (size_t i = 0; i < words.size(); ++i) {
            for (char letter : words[i]) {
                ++need[i][letter - 'a'];
                value[i] += score[letter - 'a'];
            }
        }
        const function<int(size_t)> best = [&](size_t i) {
            if (i == words.size()) return 0;
            const int skipped = best(i + 1);
            bool enough = true;
            for (int c = 0; c < 26; ++c) enough = (stock[c] -= need[i][c]) >= 0 && enough;
            const int taken = enough ? value[i] + best(i + 1) : 0;
            for (int c = 0; c < 26; ++c) stock[c] += need[i][c];
            return max(skipped, taken);
        };
        return best(0);
    }
};
