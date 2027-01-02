// Time: O(n log V), where V is the largest value
// Space: O(n)
// Topic: Number Theory, Prefix Sum, Enumeration

func maxValidSplits(nums []int) int {
	gcd := func(a, b int) int {
		for b != 0 {
			a, b = b, a%b
		}
		return a
	}
	n := len(nums)
	// prefix[i] covers nums[:i] and suffix[i] covers nums[i:].
	prefix, suffix := make([]int, n+1), make([]int, n+1)
	for i, x := range nums {
		prefix[i+1] = gcd(x, prefix[i])
	}
	for i := n - 1; i >= 0; i-- {
		suffix[i] = gcd(nums[i], suffix[i+1])
	}
	// Both sides of a valid split have the gcd of the whole array, so the valid splits lie between
	// the shortest prefix and the shortest suffix that reach it.
	score := func(skip, size, whole int) int {
		left, right := 0, 0
		for i, g := 0, 0; g != whole; i++ {
			if i != skip {
				g = gcd(nums[i], g)
				left++
			}
		}
		for i, g := n-1, 0; g != whole; i-- {
			if i != skip {
				g = gcd(nums[i], g)
				right++
			}
		}
		return max(0, size-left-right+1)
	}
	best := score(-1, n, prefix[n])
	// Removing an element that changes neither running gcd cannot help, and each of the two
	// changes at most log V times.
	for i := range n {
		if prefix[i] != prefix[i+1] || suffix[i] != suffix[i+1] {
			best = max(best, score(i, n-1, gcd(prefix[i], suffix[i+1])))
		}
	}
	return best
}
