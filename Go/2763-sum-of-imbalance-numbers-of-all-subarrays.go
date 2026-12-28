// Time: O(n)
// Space: O(n)
// Topic: Array, Hash Table, Counting

func sumImbalanceNumbers(nums []int) int {
	n := len(nums)
	// Every value x of a subarray without x+1 is followed by a gap, except the maximum.
	next := make([]int, n)
	seen := make([]int, n+2)
	for x := range seen {
		seen[x] = n
	}
	for i := n - 1; i >= 0; i-- {
		next[i] = seen[nums[i]+1]
		seen[nums[i]] = i
	}
	for x := range seen {
		seen[x] = -1
	}
	total := -n * (n + 1) / 2
	for i, x := range nums {
		// Subarrays in which i is the first occurrence of x and x+1 is missing.
		total += (i - max(seen[x], seen[x+1])) * (next[i] - i)
		seen[x] = i
	}
	return total
}
