// Time: O(n + q log n)
// Space: O(n)
// Topic: Fenwick Tree, Array
class Solution {
public:
    vector<int> countOfPeaks(vector<int>& nums, vector<vector<int>>& queries) {
        const int n = nums.size();
        vector<int> tree(n + 1);
        const auto add = [&](int i, int change) {
            for (++i; i <= n; i += i & -i) tree[i] += change;
        };
        const auto before = [&](int i) {
            int sum = 0;
            for (; i > 0; i &= i - 1) sum += tree[i];
            return sum;
        };
        const auto peak = [&](int i) {
            return i > 0 && i + 1 < n && nums[i] > nums[i - 1] && nums[i] > nums[i + 1];
        };
        for (int i = 0; i < n; ++i) {
            if (peak(i)) add(i, 1);
        }
        vector<int> answer;
        for (const auto& query : queries) {
            if (query[0] == 1) {
                // The ends of the subarray never count.
                const int low = query[1] + 1, high = query[2];
                answer.push_back(low < high ? before(high) - before(low) : 0);
                continue;
            }
            // Only the element and its two neighbours can change status.
            array<bool, 3> old{};
            for (int d = 0; d < 3; ++d) old[d] = peak(query[1] + d - 1);
            nums[query[1]] = query[2];
            for (int d = 0; d < 3; ++d) {
                const int i = query[1] + d - 1;
                if (peak(i) != old[d]) add(i, old[d] ? -1 : 1);
            }
        }
        return answer;
    }
};
