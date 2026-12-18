// Time: O(n) to build, O(log n) per query
// Space: O(n)
// Topic: Binary Search

class RangeFreqQuery {
public:
    RangeFreqQuery(vector<int>& arr) {
        for (int i = 0; i < (int)arr.size(); ++i) positions[arr[i]].push_back(i);
    }

    int query(int left, int right, int value) {
        auto it = positions.find(value);
        if (it == positions.end()) return 0;
        const vector<int>& p = it->second;
        return upper_bound(p.begin(), p.end(), right) - lower_bound(p.begin(), p.end(), left);
    }

private:
    unordered_map<int, vector<int>> positions;
};
