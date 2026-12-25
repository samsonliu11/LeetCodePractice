// Time: O(n * p) for p primes up to 1000
// Space: O(n log v)
// Topic: Number Theory, Hash Table, Greedy
class Solution {
public:
    int findValidSplit(vector<int>& nums) {
        const int n = nums.size();
        vector<vector<int>> primes(n);
        unordered_map<int, int> last;
        for (int i = 0; i < n; ++i) {
            int x = nums[i];
            const auto note = [&](int p) {
                primes[i].push_back(p);
                last[p] = i;
            };
            for (int p = 2; p * p <= x; ++p) {
                if (x % p) continue;
                note(p);
                while (x % p == 0) x /= p;
            }
            if (x > 1) note(x);
        }
        // The left part must contain every occurrence of its primes.
        for (int i = 0, needed = 0; i + 1 < n; ++i) {
            for (const int p : primes[i]) needed = max(needed, last[p]);
            if (needed == i) return i;
        }
        return -1;
    }
};
