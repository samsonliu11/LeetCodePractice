// Time: O(n * l + a * n) for name length l and alphabet size a
// Space: O(n * l)
// Topic: Hash Table, Bitmask, Counting, String
class Solution {
public:
    long long distinctNames(vector<string>& ideas) {
        unordered_map<string, int> initials;
        for (const string& idea : ideas) initials[idea.substr(1)] |= 1 << (idea[0] - 'a');
        // only[x][y]: suffixes that exist with initial x but not with y.
        long long only[26][26] = {}, total = 0;
        for (const auto& [suffix, mask] : initials) {
            for (int x = 0; x < 26; ++x) {
                for (int y = 0; mask >> x & 1 && y < 26; ++y) only[x][y] += !(mask >> y & 1);
            }
        }
        for (int x = 0; x < 26; ++x) {
            for (int y = 0; y < x; ++y) total += 2 * only[x][y] * only[y][x];
        }
        return total;
    }
};
