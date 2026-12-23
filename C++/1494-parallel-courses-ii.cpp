// Time: O(3^n)
// Space: O(2^n)
// Topic: Dynamic Programming, Bitmask
class Solution {
public:
    int minNumberOfSemesters(int n, vector<vector<int>>& relations, int k) {
        vector<int> prerequisites(n, 0);
        for (const vector<int>& relation : relations) {
            prerequisites[relation[1] - 1] |= 1 << (relation[0] - 1);
        }

        const int full = (1 << n) - 1;
        vector<int> semesters(full + 1, INT_MAX);
        semesters[0] = 0;
        for (int done = 0; done < full; ++done) {
            if (semesters[done] == INT_MAX) continue;
            int ready = 0;
            for (int course = 0; course < n; ++course) {
                if ((prerequisites[course] & ~done) == 0) ready |= 1 << course;
            }
            ready &= ~done;
            const int next = semesters[done] + 1;
            // Taking fewer courses than allowed is never better.
            if (popcount(ready) <= k) {
                semesters[done | ready] = min(semesters[done | ready], next);
                continue;
            }
            for (int chosen = ready; chosen; chosen = (chosen - 1) & ready) {
                if (popcount(chosen) == k) {
                    semesters[done | chosen] = min(semesters[done | chosen], next);
                }
            }
        }
        return semesters[full];
    }

private:
    static int popcount(int mask) { return __builtin_popcount(static_cast<unsigned>(mask)); }
};
