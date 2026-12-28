// Time: O(w + 2^l * l^2), l = distinct letters
// Space: O(l), without the output
// Topic: Graph, Topological Sort, Bitmask, Backtracking

import "math/bits"

func supersequences(words []string) [][]int {
	// Two copies of a letter around everything else satisfy all of its words, so only letters
	// used once impose an order, and that order must have no cycle.
	var after [26]uint32
	var present, loops uint32
	for _, w := range words {
		a, b := w[0]-'a', w[1]-'a'
		present |= 1<<a | 1<<b
		if a == b {
			loops |= 1 << a
		} else {
			after[a] |= 1 << b
		}
	}
	var spots []int
	for m := present &^ loops; m > 0; m &= m - 1 {
		spots = append(spots, bits.TrailingZeros32(m))
	}
	// Double as few letters as possible, besides those that have to follow themselves.
	var result [][]int
	for size := 0; len(result) == 0; size++ {
		var choose func(from, left int, doubled uint32)
		choose = func(from, left int, doubled uint32) {
			if left > 0 {
				for i := from; i+left <= len(spots); i++ {
					choose(i+1, left-1, doubled|1<<spots[i])
				}
				return
			}
			// Remove letters without successors; a cycle would remain.
			once := present &^ doubled
			for changed := true; changed; {
				changed = false
				for m := once; m > 0; m &= m - 1 {
					if v := bits.TrailingZeros32(m); after[v]&once == 0 {
						once &^= 1 << v
						changed = true
					}
				}
			}
			if once > 0 {
				return
			}
			row := make([]int, 26)
			for m := present; m > 0; m &= m - 1 {
				v := bits.TrailingZeros32(m)
				row[v] = 1 + int(doubled>>v&1)
			}
			result = append(result, row)
		}
		choose(0, size, loops)
	}
	return result
}
