// Time: O(p * log v), p = decimal palindromes up to the largest result v
// Space: O(1)
// Topic: Math, Enumeration

func kMirror(k int, n int) int64 {
	sum := 0
	// power is the place value of the leading digit in base k; the candidates only grow.
	power := 1
	mirrored := func(x int) bool {
		for x/power >= k {
			power *= k
		}
		// Most candidates already differ in their outer digits.
		if x%k != x/power {
			return false
		}
		// Reversing the lower half is enough.
		reversed := 0
		for x > reversed {
			reversed = reversed*k + x%k
			x /= k
		}
		return x == reversed || x == reversed/k
	}
	// Halves of equal length give odd palindromes first, then even ones, both increasing.
	for low := 1; ; low *= 10 {
		for _, odd := range []bool{true, false} {
			for half := low; half < 10*low; half++ {
				palindrome, rest := half, half
				if odd {
					rest /= 10
				}
				for ; rest > 0; rest /= 10 {
					palindrome = palindrome*10 + rest%10
				}
				if mirrored(palindrome) {
					sum += palindrome
					n--
					if n == 0 {
						return int64(sum)
					}
				}
			}
		}
	}
}
