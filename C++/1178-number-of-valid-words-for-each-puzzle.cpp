// Time: O(total word length + 2^6 * p) expected for p puzzles
// Space: O(w) for w words
// Topic: Bitmask, Hash Table, String, Enumeration
class Solution {
public:
    vector<int> findNumOfValidWords(vector<string>& words, vector<string>& puzzles) {
        const auto letters = [](const string& text) {
            int mask = 0;
            for (const char c : text) mask |= 1 << (c - 'a');
            return mask;
        };
        unordered_map<int, int> count;
        for (const string& word : words) {
            const int mask = letters(word);
            if (__builtin_popcount(mask) <= 7) ++count[mask];
        }
        vector<int> answer;
        answer.reserve(puzzles.size());
        for (const string& puzzle : puzzles) {
            const int first = 1 << (puzzle[0] - 'a'), rest = letters(puzzle) ^ first;
            int total = 0;
            // Enumerate every letter set that contains the first letter.
            for (int subset = rest;; subset = (subset - 1) & rest) {
                const auto found = count.find(subset | first);
                if (found != count.end()) total += found->second;
                if (!subset) break;
            }
            answer.push_back(total);
        }
        return answer;
    }
};
