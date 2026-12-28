// Time: O(nk)
// Space: O(1)
// Topic: String, Greedy, Two Pointers

func maxPalindromes(s string, k int) int {
	palindrome := func(left, right int) bool {
		for ; left < right; left, right = left+1, right-1 {
			if s[left] != s[right] {
				return false
			}
		}
		return true
	}
	// Longer palindromes contain one of length k or k+1, so take the earliest end of those.
	count, free := 0, 0
	for right := k - 1; right < len(s); right++ {
		left := right - k + 1
		if left >= free && palindrome(left, right) || left > free && palindrome(left-1, right) {
			count++
			free = right + 1
		}
	}
	return count
}
