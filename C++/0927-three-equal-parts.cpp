// Time: O(n)
// Space: O(1)
// Topic: Array, Math
class Solution {
public:
    vector<int> threeEqualParts(vector<int>& arr) {
        const int n = arr.size();
        const int ones = count(arr.begin(), arr.end(), 1);
        if (ones % 3 != 0) return {-1, -1};
        if (ones == 0) return {0, n - 1};
        // Each part holds a third of the ones; find where the significant bits of each begin.
        array<int, 3> at{};
        for (int i = 0, seen = 0; i < n; ++i) {
            if (arr[i] == 1 && seen++ % (ones / 3) == 0) at[(seen - 1) / (ones / 3)] = i;
        }
        // The last part fixes the trailing zeros, so the match must run to the end.
        for (; at[2] < n; ++at[0], ++at[1], ++at[2]) {
            if (arr[at[0]] != arr[at[2]] || arr[at[1]] != arr[at[2]]) return {-1, -1};
        }
        return {at[0] - 1, at[1]};
    }
};
