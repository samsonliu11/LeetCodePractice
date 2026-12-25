// Time: O(n + (n + log m) * log n) for largest value m
// Space: O(n)
// Topic: Heap, Greedy, Math
class Solution {
public:
    bool isPossible(vector<int>& target) {
        priority_queue<int> values(target.begin(), target.end());
        long long total = accumulate(target.begin(), target.end(), 0LL);
        // The largest value was written last, as the sum of the array just before.
        while (values.top() > 1) {
            const int largest = values.top();
            const long long rest = total - largest;
            // Next to a single 1, any value can be counted up in steps of one.
            if (rest == 1) return true;
            if (rest == 0 || largest <= rest) return false;
            // The modulo undoes repeated writes to the same index at once.
            const int before = static_cast<int>(largest % rest);
            if (before == 0) return false;
            values.pop();
            values.push(before);
            total = rest + before;
        }
        return true;
    }
};
