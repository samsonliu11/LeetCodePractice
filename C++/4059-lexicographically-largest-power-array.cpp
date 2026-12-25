// Time: O(15 n)
// Space: O(n)
// Topic: Greedy, Bit Manipulation, Partition Refinement
class Solution {
public:
    vector<int> largestPower(vector<int>& nums) {
        // Blocks in fixed order; inside a block the order is still open.
        vector<vector<int>> blocks{nums};
        vector<int> power;
        for (int bit = 14; bit >= 0; --bit) {
            int length = 0;
            for (size_t i = 0; i < blocks.size(); ++i) {
                auto& block = blocks[i];
                const auto rest = partition(block.begin(), block.end(), [&](int x) { return x >> bit & 1; });
                length += rest - block.begin();
                if (rest == block.end()) continue;
                // The first block with other numbers ends the prefix; only it has to be split.
                if (rest != block.begin()) {
                    vector<int> without(rest, block.end());
                    block.erase(rest, block.end());
                    blocks.insert(blocks.begin() + i + 1, std::move(without));
                }
                break;
            }
            power.push_back(length);
        }
        return power;
    }
};
