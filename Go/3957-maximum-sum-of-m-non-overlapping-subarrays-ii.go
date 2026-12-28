// Time: O(n log s), s = largest subarray sum
// Space: O(n)
// Topic: Array, Dynamic Programming, Monotonic Queue, Binary Search, Prefix Sum

import "math"

func maximumSum(nums []int, m int, l int, r int) int64 {
	n := len(nums)
	// Sums are scaled so that the low bits can count chosen subarrays; ties prefer fewer.
	const scale = 1 << 17
	prefix, best := make([]int, n+1), make([]int, n+1)
	for i, x := range nums {
		prefix[i+1] = prefix[i] + x*scale
	}
	queue := make([]int, n+1)
	single := math.MinInt
	// solve maximizes the sum minus penalty per subarray and returns it with the count.
	solve := func(penalty int) (int, int) {
		head, tail := 0, 0
		for i := 1; i <= n; i++ {
			best[i] = best[i-1]
			if i < l {
				continue
			}
			start := i - l
			for tail > head && best[queue[tail-1]]-prefix[queue[tail-1]] <= best[start]-prefix[start] {
				tail--
			}
			queue[tail] = start
			tail++
			if queue[head] < i-r {
				head++
			}
			from := queue[head]
			gain := prefix[i] - prefix[from] + best[from]
			best[i] = max(best[i], gain-penalty*scale-1)
			// Until something is worth choosing, every gain is a plain subarray sum.
			single = max(single, gain)
		}
		count := -best[n] & (scale - 1)
		return (best[n] + count) / scale, count
	}
	value, count := solve(0)
	if count == 0 {
		return int64(single / scale)
	}
	if count <= m {
		return int64(value)
	}
	// The optimum is concave in the count: find the smallest penalty that leaves at most m.
	low, high := 1, value
	for low < high {
		middle := (low + high) / 2
		if _, count := solve(middle); count <= m {
			high = middle
		} else {
			low = middle + 1
		}
	}
	value, _ = solve(low)
	return int64(value + low*m)
}
