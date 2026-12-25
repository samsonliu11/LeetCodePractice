// Time: O(n)
// Space: O(n)
// Topic: Sliding Window, Counting, Hash Table
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int k, int m) {
        // First starts from which fewer than limit values occur at least times each.
        Border overK(nums, k + 1, 1), underK(nums, k, 1), rare(nums, k, m);
        long long total = 0;
        for (size_t end = 0; end < nums.size(); ++end) {
            const int first = overK.extend(end), last = min(underK.extend(end), rare.extend(end));
            total += max(last - first, 0);
        }
        return total;
    }

private:
    class Border {
    public:
        Border(const vector<int>& nums, int limit, int least)
            : nums_(nums), count_(*max_element(nums.begin(), nums.end()) + 1), limit_(limit), least_(least) {}

        int extend(int end) {
            reached_ += ++count_[nums_[end]] == least_;
            while (reached_ >= limit_) reached_ -= count_[nums_[start_++]]-- == least_;
            return start_;
        }

    private:
        const vector<int>& nums_;
        vector<int> count_;
        int limit_, least_, start_ = 0, reached_ = 0;
    };
};
