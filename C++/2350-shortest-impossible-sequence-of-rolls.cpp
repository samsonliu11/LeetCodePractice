// Time: O(n)
// Space: O(k)
// Topic: Greedy, Hash Table, Counting
class Solution {
public:
    int shortestSequence(vector<int>& rolls, int k) {
        // seen[x]: last stretch that contained x; a stretch ends once it holds all numbers.
        vector<int> seen(k + 1);
        int stretch = 1, missing = k;
        for (const int x : rolls) {
            if (seen[x] == stretch) continue;
            seen[x] = stretch;
            if (--missing == 0) {
                ++stretch;
                missing = k;
            }
        }
        return stretch;
    }
};
