// Time: O(n log n + V), where V is the largest value
// Space: O(n + V)
// Topic: Suffix Array, Sorting, Array

import "slices"

func smallestUniqueSubarray(nums []int) int {
	n := len(nums)
	// Sort the suffixes by prefix doubling with counting sorts.
	order, class := make([]int, n), make([]int, n)
	byTail, spare := make([]int, n), make([]int, n)
	count := make([]int, max(slices.Max(nums), n)+1)
	arrange := func(source []int) {
		clear(count)
		for _, c := range class {
			count[c]++
		}
		for c := 1; c < len(count); c++ {
			count[c] += count[c-1]
		}
		for i := n - 1; i >= 0; i-- {
			at := source[i]
			count[class[at]]--
			order[count[class[at]]] = at
		}
	}
	for i, x := range nums {
		byTail[i], class[i] = i, x
	}
	arrange(byTail)
	for width, classes := 0, 0; classes < n; width = max(1, 2*width) {
		if width > 0 {
			next := byTail[:0]
			for i := n - width; i < n; i++ {
				next = append(next, i)
			}
			for _, at := range order {
				if at >= width {
					next = append(next, at-width)
				}
			}
			arrange(byTail)
		}
		tail := func(i int) int {
			if i+width < n {
				return class[i+width]
			}
			return -1
		}
		classes = 1
		spare[order[0]] = 0
		for i := 1; i < n; i++ {
			a, b := order[i-1], order[i]
			if class[a] != class[b] || tail(a) != tail(b) {
				classes++
			}
			spare[b] = classes - 1
		}
		class, spare = spare, class
	}
	// class is now the rank of each suffix. shared[r] is the common prefix of ranks r-1 and r.
	shared := make([]int, n+1)
	length := 0
	for i, r := range class {
		if r == 0 {
			length = 0
			continue
		}
		j := order[r-1]
		for i+length < n && j+length < n && nums[i+length] == nums[j+length] {
			length++
		}
		shared[r] = length
		length = max(length-1, 0)
	}
	// A prefix of a suffix is unique once it is longer than what either neighbour shares.
	best := n
	for r, at := range order {
		if size := max(shared[r], shared[r+1]) + 1; at+size <= n {
			best = min(best, size)
		}
	}
	return best
}
