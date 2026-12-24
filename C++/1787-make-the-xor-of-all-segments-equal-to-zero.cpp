// Time: O(n * X) for X = 1024 XOR states
// Space: O(n + X)
// Topic: Dynamic Programming, Bit Manipulation
class Solution {
public:
    int minChanges(vector<int>& nums, int k) {
        constexpr int kStates = 1 << 10;
        const int n = nums.size();
        // Equal XORs of adjacent windows force nums[i] == nums[i + k], so each residue shares one value.
        vector<int> cost(kStates, n + 1), next(kStates), frequency(kStates);
        cost[0] = 0;
        for (int residue = 0; residue < k; ++residue) {
            vector<int> distinct;
            int size = 0;
            for (int i = residue; i < n; i += k, ++size) {
                if (frequency[nums[i]]++ == 0) distinct.push_back(nums[i]);
            }
            // Rewriting the whole group reaches any state from the cheapest predecessor.
            fill(next.begin(), next.end(), *min_element(cost.begin(), cost.end()) + size);
            for (int value : distinct) {
                const int kept = size - frequency[value];
                for (int state = 0; state < kStates; ++state) {
                    next[state] = min(next[state], cost[state ^ value] + kept);
                }
                frequency[value] = 0;
            }
            swap(cost, next);
        }
        return cost[0];
    }
};
