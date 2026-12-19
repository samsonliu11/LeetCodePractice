// Time: O(n)
// Space: O(n)
// Topic: Greedy

class Solution {
public:
    int strongPasswordChecker(string password) {
        const int n = password.size();
        bool lower = false, upper = false, digit = false;
        for (char c : password) {
            lower |= islower(static_cast<unsigned char>(c)) != 0;
            upper |= isupper(static_cast<unsigned char>(c)) != 0;
            digit |= isdigit(static_cast<unsigned char>(c)) != 0;
        }
        const int missing = !lower + !upper + !digit;
        vector<int> runs;
        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && password[j] == password[i]) ++j;
            if (j - i >= 3) runs.push_back(j - i);
            i = j;
        }
        if (n < 6) return max(missing, 6 - n);
        int replaces = 0;
        for (int len : runs) replaces += len / 3;
        if (n <= 20) return max(missing, replaces);

        int deletions = n - 20;
        int left = deletions;
        // A deletion saves a replacement once a run's length hits a multiple of 3:
        // runs with len % 3 == 0 need 1 deletion, % 3 == 1 need 2, then every 3 more.
        for (int mod = 0; mod < 3 && left > 0; ++mod) {
            for (int& len : runs) {
                if (len < 3 || len % 3 != mod || left == 0) continue;
                const int use = min(left, mod + 1);
                len -= use;
                left -= use;
            }
        }
        replaces = 0;
        for (int len : runs) {
            if (len >= 3) replaces += len / 3;
        }
        // Remaining deletions each shorten some run by 3 to drop one replacement.
        replaces = max(0, replaces - left / 3);
        return deletions + max(missing, replaces);
    }
};
