// Time: O((n + q) * sqrt(n) + n log n)
// Space: O(n * sqrt(n))
// Topic: Square Root Decomposition, Counting, Coordinate Compression

import (
	"math"
	"slices"
	"sort"
)

func subarrayMajority(nums []int, queries [][]int) []int {
	n := len(nums)
	values := slices.Clone(nums)
	slices.Sort(values)
	values = slices.Compact(values)
	ranks := make([]int32, n)
	for i, x := range nums {
		ranks[i] = int32(sort.SearchInts(values, x))
	}
	width := max(1, int(math.Sqrt(float64(n))))
	blocks := n / width

	// before[b][v] counts v in the first b blocks; mode[a][b] is the smallest most frequent
	// value of blocks a..b-1.
	before := make([][]int32, blocks+1)
	before[0] = make([]int32, len(values))
	for b := range blocks {
		before[b+1] = slices.Clone(before[b])
		for _, v := range ranks[b*width : (b+1)*width] {
			before[b+1][v]++
		}
	}
	mode := make([][]int32, blocks)
	count := make([]int32, len(values))
	for a := range blocks {
		clear(count)
		mode[a] = make([]int32, blocks+1)
		best := ranks[a*width]
		for i := a * width; i < blocks*width; i++ {
			v := ranks[i]
			count[v]++
			if count[v] > count[best] || count[v] == count[best] && v < best {
				best = v
			}
			if (i+1)%width == 0 {
				mode[a][(i+1)/width] = best
			}
		}
	}

	clear(count)
	answer := make([]int, len(queries))
	for i, q := range queries {
		low, high := q[0], q[1]+1
		from, to := (low+width-1)/width, min(high/width, blocks)
		best, most := int32(0), int32(0)
		head, tail := ranks[low:high], ranks[:0]
		inner := from < to
		if inner {
			best = mode[from][to]
			most = before[to][best] - before[from][best]
			head, tail = ranks[low:from*width], ranks[to*width:high]
		}
		// Only values outside the full blocks can overtake the stored mode.
		for _, part := range [2][]int32{head, tail} {
			for _, v := range part {
				count[v]++
				total := count[v]
				if inner {
					total += before[to][v] - before[from][v]
				}
				if total > most || total == most && v < best {
					best, most = v, total
				}
			}
		}
		for _, part := range [2][]int32{head, tail} {
			for _, v := range part {
				count[v] = 0
			}
		}
		answer[i] = -1
		if int(most) >= q[2] {
			answer[i] = values[best]
		}
	}
	return answer
}
