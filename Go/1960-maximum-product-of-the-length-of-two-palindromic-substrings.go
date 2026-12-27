// Time: O(n)
// Space: O(n)
// Topic: Manacher's Algorithm, Dynamic Programming, String

func maxProduct(s string) int64 {
	n := len(s)
	// ending[i] and starting[i] are the longest odd palindromes that end or start at i.
	ending, starting := make([]int, n), make([]int, n)
	radius := make([]int, n)
	for i, center, right := 0, 0, 0; i < n; i++ {
		size := 1
		if i < right {
			size = min(radius[2*center-i], right-i)
		}
		for i >= size && i+size < n && s[i-size] == s[i+size] {
			size++
		}
		radius[i] = size
		if i+size > right {
			center, right = i, i+size
		}
		ending[i+size-1] = max(ending[i+size-1], 2*size-1)
		starting[i-size+1] = max(starting[i-size+1], 2*size-1)
	}
	// Dropping both outer letters leaves a palindrome that is two shorter.
	for i := n - 2; i >= 0; i-- {
		ending[i] = max(ending[i], ending[i+1]-2)
	}
	for i := 1; i < n; i++ {
		starting[i] = max(starting[i], starting[i-1]-2)
	}
	for i := n - 2; i >= 0; i-- {
		starting[i] = max(starting[i], starting[i+1])
	}
	best, longest := 0, 0
	for i := range n - 1 {
		longest = max(longest, ending[i])
		best = max(best, longest*starting[i+1])
	}
	return int64(best)
}
