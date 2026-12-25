// Time: O(n log n log v) for values up to v
// Space: O(n)
// Topic: Heap (Priority Queue), Simulation, Fast Exponentiation, Sorting
class Solution {
public:
    vector<int> getFinalState(vector<int>& nums, int k, int multiplier) {
        if (multiplier == 1) return nums;
        constexpr int kMod = 1'000'000'007;
        const int n = nums.size();
        const long long top = *max_element(nums.begin(), nums.end());
        using Entry = pair<long long, int>;
        vector<Entry> state(n);
        for (int i = 0; i < n; ++i) state[i] = {nums[i], i};
        // Products within the original maximum always come before any larger one.
        auto grown = state;
        long long steps = 0;
        for (auto& [value, i] : grown) {
            for (; value * multiplier <= top; ++steps) value *= multiplier;
        }
        if (steps <= k) {
            state.swap(grown);
            k -= static_cast<int>(steps);
        } else {
            // Too few operations for that phase: play them out.
            priority_queue<Entry, vector<Entry>, greater<>> heap(greater<>(), std::move(state));
            for (; k > 0; --k) {
                const auto [value, i] = heap.top();
                heap.pop();
                heap.emplace(value * multiplier, i);
            }
            for (state.clear(); !heap.empty(); heap.pop()) state.push_back(heap.top());
        }
        // From here on every product passes all other values, so the elements take turns.
        sort(state.begin(), state.end());
        const long long rounds = power(multiplier, k / n), extra = rounds * multiplier % kMod;
        for (int turn = 0; turn < n; ++turn) {
            const auto [value, i] = state[turn];
            nums[i] = static_cast<int>(value % kMod * (turn < k % n ? extra : rounds) % kMod);
        }
        return nums;
    }

private:
    static long long power(long long base, int exponent) {
        long long result = 1;
        for (; exponent; exponent >>= 1, base = base * base % 1'000'000'007) {
            if (exponent & 1) result = result * base % 1'000'000'007;
        }
        return result;
    }
};
