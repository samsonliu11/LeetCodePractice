// Time: O((v + n + q) log n) for values up to v
// Space: O(v + n)
// Topic: Segment Tree, Ordered Set, Number Theory
class Solution {
public:
    vector<int> maximumCount(vector<int>& nums, vector<vector<int>>& queries) {
        const int n = nums.size(), limit = 100001;
        vector<char> composite(limit);
        composite[1] = 1;
        for (int p = 2; p * p < limit; ++p) {
            for (int m = p * p; !composite[p] && m < limit; m += p) composite[m] = 1;
        }
        leaves_ = 1;
        while (leaves_ < n) leaves_ *= 2;
        most_.assign(2 * leaves_, 0);
        added_.assign(2 * leaves_, 0);
        unordered_map<int, set<int>> places;
        int primes = 0;
        // Splits k in (first, last] see the prime on both sides.
        const auto toggle = [&](const set<int>& where, int change) {
            if (where.size() > 1) add(*where.begin() + 1, *where.rbegin(), change);
        };
        const auto place = [&](int i, bool insert) {
            if (composite[nums[i]]) return;
            auto& where = places[nums[i]];
            toggle(where, -1);
            primes -= !where.empty();
            if (insert) where.insert(i);
            else where.erase(i);
            primes += !where.empty();
            toggle(where, 1);
        };
        for (int i = 0; i < n; ++i) place(i, true);
        vector<int> answer;
        for (const auto& query : queries) {
            place(query[0], false);
            nums[query[0]] = query[1];
            place(query[0], true);
            answer.push_back(primes + most_[1]);
        }
        return answer;
    }

private:
    // most_[v] includes added_[v] but not the additions pending at its ancestors.
    void add(int low, int high, int change) {
        const auto apply = [&](int v) {
            most_[v] += change;
            added_[v] += change;
        };
        int l = low + leaves_, r = high + leaves_ + 1;
        const int first = l, last = r - 1;
        for (; l < r; l /= 2, r /= 2) {
            if (l & 1) apply(l++);
            if (r & 1) apply(--r);
        }
        for (int v : {first / 2, last / 2}) {
            for (; v; v /= 2) most_[v] = max(most_[2 * v], most_[2 * v + 1]) + added_[v];
        }
    }

    int leaves_ = 0;
    vector<int> most_, added_;
};
