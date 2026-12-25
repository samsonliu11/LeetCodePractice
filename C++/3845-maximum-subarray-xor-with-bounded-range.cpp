// Time: O(n log v) for values below v
// Space: O(n + v)
// Topic: Trie, Sliding Window, Monotonic Queue, Prefix Sum
class Solution {
public:
    int maxXor(vector<int>& nums, int k) {
        constexpr int kBits = 15;
        const int n = nums.size();
        // Implicit trie: latest prefix whose XOR starts with the bits of the node; -1 for none.
        vector<int> latest(2 << kBits, -1);
        const auto insert = [&](int prefix, int index) {
            for (int node = (1 << kBits) + prefix; node > 0; node /= 2) latest[node] = index;
        };
        insert(0, 0);
        deque<int> highs, lows;
        int best = 0;
        for (int end = 0, start = 0, prefix = 0; end < n; ++end) {
            while (!highs.empty() && nums[highs.back()] <= nums[end]) highs.pop_back();
            while (!lows.empty() && nums[lows.back()] >= nums[end]) lows.pop_back();
            highs.push_back(end);
            lows.push_back(end);
            for (; nums[highs.front()] - nums[lows.front()] > k; ++start) {
                if (highs.front() == start) highs.pop_front();
                if (lows.front() == start) lows.pop_front();
            }
            prefix ^= nums[end];
            // Prefixes from start on are allowed; follow the opposite bit when one of them is there.
            int node = 1;
            for (int bit = kBits - 1; bit >= 0; --bit) {
                const int wanted = 2 * node + (~prefix >> bit & 1);
                node = latest[wanted] >= start ? wanted : wanted ^ 1;
            }
            best = max(best, (node - (1 << kBits)) ^ prefix);
            insert(prefix, end + 1);
        }
        return best;
    }
};
