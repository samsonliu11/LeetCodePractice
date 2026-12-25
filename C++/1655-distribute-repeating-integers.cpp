// Time: O(m * 3^m + n) for m customers
// Space: O(2^m)
// Topic: Dynamic Programming, Bitmask
class Solution {
public:
    bool canDistribute(vector<int>& nums, vector<int>& quantity) {
        const int customers = quantity.size(), full = (1 << customers) - 1;
        vector<int> stock(1001);
        for (int num : nums) ++stock[num];
        // Each customer uses one value, so the most frequent values suffice.
        sort(stock.rbegin(), stock.rend());
        stock.resize(customers);

        vector<int> demand(full + 1);
        for (int mask = 1; mask <= full; ++mask) {
            const int lowest = __builtin_ctz(mask);
            demand[mask] = demand[mask & (mask - 1)] + quantity[lowest];
        }
        vector<char> served(full + 1);
        served[0] = 1;
        for (int amount : stock) {
            // Descending masks read only sets served without the current value.
            for (int mask = full; mask > 0; --mask) {
                for (int part = mask; part > 0 && !served[mask]; part = (part - 1) & mask) {
                    if (demand[part] <= amount && served[mask ^ part]) served[mask] = 1;
                }
            }
        }
        return served[full];
    }
};
