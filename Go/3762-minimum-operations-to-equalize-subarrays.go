// Time: O((n + q) log n), q = queries.length
// Space: O(n log n)
// Topic: Array, Median, Wavelet Matrix, Prefix Sum

import (
	"math/bits"
	"slices"
	"sort"
)

func minOperations(nums []int, k int, queries [][]int) []int64 {
	n := len(nums)
	// Within one residue class every operation moves nums[i]/k by one, so the median is best.
	row, prefix := make([]int, n), make([]int, n+1)
	uniform := make([]int, n) // first index of the run with the same residue
	for i, x := range nums {
		row[i] = x / k
		prefix[i+1] = prefix[i] + row[i]
		if i > 0 && nums[i-1]%k == x%k {
			uniform[i] = uniform[i-1]
		} else {
			uniform[i] = i
		}
	}
	values := slices.Clone(row)
	slices.Sort(values)
	values = slices.Compact(values)
	// Every level splits the row stably by one bit of the value rank, zeros first.
	type level struct {
		zeros []int32 // zeros before a position
		sums  []int   // sum of the values with a zero bit before a position
	}
	levels := make([]level, bits.Len(uint(len(values)-1)))
	ranks, ones := make([]int32, n), make([]int32, 0, n)
	for i, x := range row {
		ranks[i] = int32(sort.SearchInts(values, x))
	}
	for b := len(levels) - 1; b >= 0; b-- {
		zeros, sums := make([]int32, n+1), make([]int, n+1)
		ones = ones[:0]
		for i, rank := range ranks {
			zeros[i+1], sums[i+1] = zeros[i], sums[i]
			if rank>>b&1 == 0 {
				ranks[zeros[i]] = rank
				zeros[i+1]++
				sums[i+1] += values[rank]
			} else {
				ones = append(ones, rank)
			}
		}
		copy(ranks[zeros[n]:], ones)
		levels[b] = level{zeros, sums}
	}

	result := make([]int64, len(queries))
	for i, query := range queries {
		left, right := query[0], query[1]+1
		if uniform[right-1] > left {
			result[i] = -1
			continue
		}
		size, total := right-left, prefix[right]-prefix[left]
		wanted := size / 2
		rank, smaller, sum := 0, 0, 0
		for b := len(levels) - 1; b >= 0; b-- {
			zeros, sums := levels[b].zeros, levels[b].sums
			from, to := int(zeros[left]), int(zeros[right])
			if wanted < to-from {
				left, right = from, to
				continue
			}
			// The median has a one here; skip all smaller values with a zero.
			wanted -= to - from
			smaller += to - from
			sum += sums[right] - sums[left]
			rank |= 1 << b
			left, right = left-from+int(zeros[n]), right-to+int(zeros[n])
		}
		median := values[rank]
		result[i] = int64(median*smaller - sum + total - sum - median*(size-smaller))
	}
	return result
}
