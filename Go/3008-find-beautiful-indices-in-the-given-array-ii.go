// Time: O(|s| + |a| + |b|)
// Space: O(|s| + |a| + |b|)
// Topic: Knuth-Morris-Pratt, Two Pointers, String

func beautifulIndices(s string, a string, b string, k int) []int {
	find := func(pattern string) []int {
		// border[i] is the longest proper border of pattern[:i+1].
		border := make([]int, len(pattern))
		var starts []int
		for i, size := 1, 0; i < len(pattern); i++ {
			for size > 0 && pattern[i] != pattern[size] {
				size = border[size-1]
			}
			if pattern[i] == pattern[size] {
				size++
			}
			border[i] = size
		}
		for i, size := 0, 0; i < len(s); i++ {
			for size > 0 && (size == len(pattern) || s[i] != pattern[size]) {
				size = border[size-1]
			}
			if s[i] == pattern[size] {
				size++
			}
			if size == len(pattern) {
				starts = append(starts, i-size+1)
				size = border[size-1]
			}
		}
		return starts
	}
	result := []int{}
	partners, next := find(b), 0
	for _, i := range find(a) {
		for next < len(partners) && partners[next] < i-k {
			next++
		}
		if next < len(partners) && partners[next] <= i+k {
			result = append(result, i)
		}
	}
	return result
}
