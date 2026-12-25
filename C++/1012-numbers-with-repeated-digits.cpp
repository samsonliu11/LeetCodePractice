// Time: O(log^2 n)
// Space: O(log n)
// Topic: Math, Counting, Combinatorics
class Solution {
public:
    int numDupDigitsAtMostN(int n) {
        const string limit = to_string(static_cast<long long>(n) + 1);
        const int length = limit.size();
        // Ways to fill `slots` places with different digits taken from `left` unused ones.
        const auto arrangements = [](int left, int slots) {
            int ways = 1;
            for (int i = 0; i < slots; ++i) ways *= left - i;
            return ways;
        };
        int distinct = 0;
        for (int size = 1; size < length; ++size) distinct += 9 * arrangements(9, size - 1);
        // Same length: numbers that first drop below n + 1 at position i.
        vector<bool> used(10);
        for (int i = 0; i < length; ++i) {
            const int current = limit[i] - '0';
            for (int digit = i == 0 ? 1 : 0; digit < current; ++digit) {
                if (!used[digit]) distinct += arrangements(9 - i, length - 1 - i);
            }
            if (used[current]) break;
            used[current] = true;
        }
        return n - distinct;
    }
};
