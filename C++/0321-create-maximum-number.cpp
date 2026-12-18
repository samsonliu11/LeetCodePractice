// Time: O(k * (m + n)^2)
// Space: O(m + n)
// Topic: Monotonic Stack

class Solution {
public:
    vector<int> maxNumber(vector<int>& nums1, vector<int>& nums2, int k) {
        const int m = nums1.size(), n = nums2.size();
        vector<int> best;
        for (int take = max(0, k - n); take <= min(k, m); ++take) {
            vector<int> cand = merge(pick(nums1, take), pick(nums2, k - take));
            if (cand > best) best = cand;
        }
        return best;
    }

private:
    static vector<int> pick(const vector<int>& nums, int len) {
        vector<int> stack;
        int drop = nums.size() - len;
        for (int x : nums) {
            while (drop > 0 && !stack.empty() && stack.back() < x) {
                stack.pop_back();
                --drop;
            }
            stack.push_back(x);
        }
        stack.resize(len);
        return stack;
    }

    static vector<int> merge(const vector<int>& a, const vector<int>& b) {
        vector<int> out;
        size_t i = 0, j = 0;
        while (i < a.size() || j < b.size()) {
            // On ties, compare the remaining suffixes so the larger continuation is used first.
            if (lexicographical_compare(b.begin() + j, b.end(), a.begin() + i, a.end()))
                out.push_back(a[i++]);
            else
                out.push_back(b[j++]);
        }
        return out;
    }
};
