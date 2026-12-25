// Time: O(n log n)
// Space: O(n)
// Topic: Segment Tree, Sweep Line, Hash Table
class Solution {
public:
    int longestBalanced(vector<int>& nums) {
        const int n = nums.size();
        // By start: distinct even minus odd values up to the current end. Start n stays at zero.
        Balance balance(n + 1);
        unordered_map<int, int> last;
        int best = 0;
        for (int end = 0; end < n; ++end) {
            const auto [place, fresh] = last.try_emplace(nums[end], -1);
            // Starts up to the previous occurrence have counted this value already.
            balance.add(place->second + 1, end + 1, nums[end] % 2 ? -1 : 1);
            place->second = end;
            best = max(best, end + 1 - balance.firstZero());
        }
        return best;
    }

private:
    class Balance {
    public:
        explicit Balance(int size) : size_(size), low_(4 * size), high_(4 * size), extra_(4 * size) {}

        void add(int from, int to, int change) { add(1, 0, size_, from, to, change); }

        int firstZero() const {
            int node = 1, begin = 0, end = size_, wanted = 0;
            while (end - begin > 1) {
                // Neighbors differ by at most one, so every value between the extremes occurs.
                wanted -= extra_[node];
                node *= 2;
                const int middle = (begin + end) / 2;
                if (low_[node] <= wanted && wanted <= high_[node]) {
                    end = middle;
                } else {
                    ++node;
                    begin = middle;
                }
            }
            return begin;
        }

    private:
        void add(int node, int begin, int end, int from, int to, int change) {
            if (to <= begin || end <= from) return;
            if (from <= begin && end <= to) {
                low_[node] += change;
                high_[node] += change;
                extra_[node] += change;
                return;
            }
            const int middle = (begin + end) / 2;
            add(2 * node, begin, middle, from, to, change);
            add(2 * node + 1, middle, end, from, to, change);
            low_[node] = min(low_[2 * node], low_[2 * node + 1]) + extra_[node];
            high_[node] = max(high_[2 * node], high_[2 * node + 1]) + extra_[node];
        }

        int size_;
        vector<int> low_, high_, extra_;
    };
};
