// Time: O(n)
// Space: O(n)
// Topic: Greedy, Graph

import "slices"

func minSwapsCouples(row []int) int {
	seats := slices.Clone(row)
	position := make([]int, len(seats))
	for i, person := range seats {
		position[person] = i
	}
	swaps := 0
	for i := 0; i < len(seats); i += 2 {
		partner := seats[i] ^ 1
		at := position[partner]
		if at == i+1 {
			continue
		}
		// Each such swap splits one cycle of misplaced couples, which is the most a swap can do.
		seats[at] = seats[i+1]
		position[seats[at]] = at
		swaps++
	}
	return swaps
}
