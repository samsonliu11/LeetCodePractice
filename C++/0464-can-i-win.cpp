// Time: O(2^M * M)
// Space: O(2^M)
// Topic: Bitmask DP, Game Theory

class Solution {
public:
    bool canIWin(int maxChoosableInteger, int desiredTotal) {
        const int m = maxChoosableInteger;
        if (desiredTotal <= 0) return true;
        if (m * (m + 1) / 2 < desiredTotal) return false;
        // memo[used]: 1 if the mover wins, 2 if not; used alone determines the remaining total.
        vector<char> memo(1 << m, 0);
        function<bool(int, int)> wins = [&](int used, int remaining) {
            if (memo[used]) return memo[used] == 1;
            bool result = false;
            for (int x = m; x >= 1 && !result; --x) {
                const int bit = 1 << (x - 1);
                if (used & bit) continue;
                result = x >= remaining || !wins(used | bit, remaining - x);
            }
            memo[used] = result ? 1 : 2;
            return result;
        };
        return wins(0, desiredTotal);
    }
};
