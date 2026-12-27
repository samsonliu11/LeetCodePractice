// Time: O(n^2)
// Space: O(n^2)
// Topic: Dynamic Programming, Hash Table

import "slices"

func canCross(stones []int) bool {
	n := len(stones)
	index := make(map[int]int, n)
	for i, position := range stones {
		index[position] = i
	}
	// reached[i][k] means stone i can be entered with a jump of k; jumps never exceed i.
	reached := make([][]bool, n)
	for i := range reached {
		reached[i] = make([]bool, n+1)
	}
	reached[0][0] = true
	for i, position := range stones {
		for k := range i + 1 {
			if !reached[i][k] {
				continue
			}
			for jump := max(1, k-1); jump <= k+1; jump++ {
				if next, found := index[position+jump]; found {
					reached[next][jump] = true
				}
			}
		}
	}
	return slices.Contains(reached[n-1], true)
}
