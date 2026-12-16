// Time:  O(n^(t/m + 1)), t = target, m = min(candidates)
// Space: O(t/m)
// Topic: Backtracking

class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> result;
        vector<int> path;
        backtrack(candidates, 0, target, path, result);
        return result;
    }

private:
    void backtrack(const vector<int>& candidates, int start, int remaining,
                   vector<int>& path, vector<vector<int>>& result) {
        if (remaining == 0) {
            result.push_back(path);
            return;
        }
        for (int i = start; i < static_cast<int>(candidates.size()) && candidates[i] <= remaining; ++i) {
            path.push_back(candidates[i]);
            backtrack(candidates, i, remaining - candidates[i], path, result);
            path.pop_back();
        }
    }
};
