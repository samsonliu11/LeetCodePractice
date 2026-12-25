// Time: O(log p) per query after listing the p special numbers up to 16 digits
// Space: O(p)
// Topic: Enumeration, Backtracking, Sorting
class Solution {
public:
    long long specialPalindrome(long long n) {
        static const vector<long long> special = generate();
        return *upper_bound(special.begin(), special.end(), n);
    }

private:
    static vector<long long> generate() {
        vector<long long> found;
        for (int mask = 1; mask < 1 << 9; ++mask) {
            string half, middle;
            int length = 0, odd = 0;
            for (int digit = 1; digit <= 9; ++digit) {
                if (!(mask >> (digit - 1) & 1)) continue;
                length += digit;
                odd += digit % 2;
                half.append(digit / 2, static_cast<char>('0' + digit));
                if (digit % 2) middle = static_cast<char>('0' + digit);
            }
            // 16 digits already cover everything above the largest n.
            if (odd > 1 || length > 16) continue;
            do {
                found.push_back(stoll(half + middle + string(half.rbegin(), half.rend())));
            } while (next_permutation(half.begin(), half.end()));
        }
        sort(found.begin(), found.end());
        return found;
    }
};
