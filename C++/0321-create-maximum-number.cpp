// Time: O(k * (m + n + k^2))
// Space: O(m + n + k)
// Topic: Greedy, Monotonic Stack, Two Pointers
class Solution {
public:
    vector<int> maxNumber(vector<int>& nums1, vector<int>& nums2, int k) {
        const int m = nums1.size(), n = nums2.size();
        vector<int> best;
        for (int first = max(0, k - n); first <= min(k, m); ++first) {
            const auto a = largest(nums1, first), b = largest(nums2, k - first);
            vector<int> merged;
            merged.reserve(k);
            // Always take from the larger remainder; on equal digits the later ones decide.
            for (auto x = a.begin(), y = b.begin(); x != a.end() || y != b.end();) {
                const bool second = lexicographical_compare(x, a.end(), y, b.end());
                merged.push_back(second ? *y++ : *x++);
            }
            best = max(best, merged);
        }
        return best;
    }

private:
    // Returns the largest subsequence of the given length.
    static vector<int> largest(const vector<int>& nums, int length) {
        int spare = static_cast<int>(nums.size()) - length;
        vector<int> kept;
        for (int digit : nums) {
            for (; spare > 0 && !kept.empty() && kept.back() < digit; --spare) kept.pop_back();
            kept.push_back(digit);
        }
        kept.resize(length);
        return kept;
    }
};
