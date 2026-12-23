// Time: O(n)
// Space: O(1)
// Topic: Greedy, Counting
class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        array<int, 26> count{};
        for (char task : tasks) ++count[task - 'A'];
        const int highest = *max_element(count.begin(), count.end());
        const int ties = static_cast<int>(std::count(count.begin(), count.end(), highest));
        // The most frequent tasks fix a frame of (highest - 1) cooldown blocks plus a tail.
        const int frame = (highest - 1) * (n + 1) + ties;
        return max(frame, static_cast<int>(tasks.size()));
    }
};
