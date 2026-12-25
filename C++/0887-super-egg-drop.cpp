// Time: O(k log n)
// Space: O(k)
// Topic: Dynamic Programming, Math
class Solution {
public:
    int superEggDrop(int k, int n) {
        // floors[e]: building height that the moves so far can settle with e eggs.
        vector<int> floors(k + 1);
        int moves = 0;
        while (floors[k] < n) {
            ++moves;
            // The first drop splits off the floors below (egg broke) and above (it survived).
            for (int eggs = k; eggs > 0; --eggs) floors[eggs] += floors[eggs - 1] + 1;
        }
        return moves;
    }
};
