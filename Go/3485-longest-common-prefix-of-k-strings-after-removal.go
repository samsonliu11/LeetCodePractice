// Time: O(N log n), where N is the total length of the n words
// Space: O(n)
// Topic: Sorting, Monotonic Queue, String

import (
	"slices"
	"strings"
)

func longestCommonPrefix(words []string, k int) []int {
	n := len(words)
	answer := make([]int, n)
	if k >= n {
		return answer
	}
	order := make([]int, n)
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return strings.Compare(words[a], words[b]) })
	// Sorted neighbors share the most, so the best k words are consecutive, and the prefix common
	// to a sorted range is the one common to its two ends.
	shared := func(first, last int) int {
		a, b := words[order[first]], words[order[last]]
		size := 0
		for size < min(len(a), len(b)) && a[size] == b[size] {
			size++
		}
		return size
	}
	// before[i] and after[i] are the best ranges of k words inside [0, i) and [i, n).
	before, after := make([]int, n+1), make([]int, n+1)
	for i := k; i <= n; i++ {
		before[i] = max(before[i-1], shared(i-k, i-1))
	}
	for i := n - k; i >= 0; i-- {
		after[i] = max(after[i+1], shared(i, i+k-1))
	}
	// The queue yields the best range of k+1 words that contains the removed one.
	type window struct{ start, size int }
	var queue []window
	for i, word := range order {
		if i+k < n {
			size := shared(i, i+k)
			for len(queue) > 0 && queue[len(queue)-1].size <= size {
				queue = queue[:len(queue)-1]
			}
			queue = append(queue, window{i, size})
		}
		if queue[0].start < i-k {
			queue = queue[1:]
		}
		answer[word] = max(before[i], after[i+1], queue[0].size)
	}
	return answer
}
