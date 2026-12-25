// Time: O(a * b + n1) for string lengths a and b
// Space: O(b)
// Topic: String, Dynamic Programming
class Solution {
public:
    int getMaxRepetitions(string s1, int n1, string s2, int n2) {
        const int length = s2.size();
        // matched[p]: letters of the endless s2 consumed by one s1 when starting at position p.
        vector<int> matched(length);
        for (int start = 0; start < length; ++start) {
            for (char letter : s1) {
                matched[start] += letter == s2[(start + matched[start]) % length];
            }
        }
        // At most 100 letters per copy of s1, so the total stays within 10^8.
        int total = 0;
        for (int copy = 0; copy < n1; ++copy) total += matched[total % length];
        return total / length / n2;
    }
};
