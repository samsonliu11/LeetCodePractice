// Time: O(min(m, n) * log(mn))
// Space: O(1)
// Topic: Matrix, Binary Search

func findKthNumber(m int, n int, k int) int {
	if m > n {
		m, n = n, m
	}
	low, high := 1, m*n
	for low < high {
		middle := (low + high) / 2
		// Row i holds the multiples of i, at most n of them.
		count := 0
		for i := 1; i <= min(m, middle); i++ {
			count += min(middle/i, n)
		}
		if count >= k {
			high = middle
		} else {
			low = middle + 1
		}
	}
	return low
}
