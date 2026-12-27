// Time: O(n log n + q)
// Space: O(n log n)
// Topic: Sparse Table, String, Range Query

import "math/bits"

func maxActiveSectionsAfterTrade(s string, queries [][]int) []int {
	n := len(s)
	// Block b covers the zeros in [starts[b], ends[b]); from[i] is the first block ending after i.
	var starts, ends []int
	from := make([]int, n+1)
	for i := range n {
		if s[i] == '0' {
			if i == 0 || s[i-1] == '1' {
				starts, ends = append(starts, i), append(ends, i)
			}
			ends[len(ends)-1] = i + 1
			from[i] = len(starts) - 1
		} else {
			from[i] = len(starts)
		}
	}
	active := n
	for b := range starts {
		active -= ends[b] - starts[b]
	}
	// table[j][b] is the best sum of two neighboring blocks among 2^j pairs starting at b.
	table := [][]int{make([]int, max(0, len(starts)-1))}
	for b := range table[0] {
		table[0][b] = ends[b] - starts[b] + ends[b+1] - starts[b+1]
	}
	for width := 1; 2*width <= len(table[0]); width *= 2 {
		previous := table[len(table)-1]
		row := make([]int, len(table[0])-2*width+1)
		for b := range row {
			row[b] = max(previous[b], previous[b+width])
		}
		table = append(table, row)
	}

	answer := make([]int, len(queries))
	for i, q := range queries {
		answer[i] = active
		low, high := q[0], q[1]+1
		first, last := from[low], from[q[1]]
		if s[q[1]] == '1' {
			last--
		}
		if first >= last {
			continue
		}
		// Merging two neighboring zero blocks gains both; only the outer blocks may be cut.
		head, tail := ends[first]-max(low, starts[first]), min(high, ends[last])-starts[last]
		gain := head + tail
		if first+1 < last {
			gain = max(head+ends[first+1]-starts[first+1], tail+ends[last-1]-starts[last-1])
			if count := last - first - 2; count > 0 {
				j := bits.Len(uint(count)) - 1
				gain = max(gain, table[j][first+1], table[j][last-1-1<<j])
			}
		}
		answer[i] += gain
	}
	return answer
}
