// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Heap
class Solution {
public:
    int scheduleCourse(vector<vector<int>>& courses) {
        sort(courses.begin(), courses.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        priority_queue<int> taken;
        long long elapsed = 0;
        for (const vector<int>& course : courses) {
            taken.push(course[0]);
            elapsed += course[0];
            // Dropping the longest course keeps the count and minimizes elapsed time.
            if (elapsed > course[1]) {
                elapsed -= taken.top();
                taken.pop();
            }
        }
        return static_cast<int>(taken.size());
    }
};
