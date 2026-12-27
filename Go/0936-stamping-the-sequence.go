// Time: O(m * (n - m + 1)), where m is the stamp length
// Space: O(m * (n - m + 1))
// Topic: Greedy, Queue, String

import "slices"

func movesToStamp(stamp string, target string) []int {
	m, n := len(stamp), len(target)
	// Work backwards: a window whose uncleared letters all match the stamp can be lifted off.
	mismatches := make([]int, n-m+1)
	waiting := make([][]int, n)
	var moves []int
	for start := range mismatches {
		for i := range m {
			if target[start+i] != stamp[i] {
				mismatches[start]++
				waiting[start+i] = append(waiting[start+i], start)
			}
		}
		if mismatches[start] == 0 {
			moves = append(moves, start)
		}
	}
	cleared := make([]bool, n)
	left := n
	for head := 0; head < len(moves); head++ {
		for i := moves[head]; i < moves[head]+m; i++ {
			if cleared[i] {
				continue
			}
			cleared[i] = true
			left--
			for _, start := range waiting[i] {
				if mismatches[start]--; mismatches[start] == 0 {
					moves = append(moves, start)
				}
			}
		}
	}
	if left > 0 {
		return []int{}
	}
	slices.Reverse(moves)
	return moves
}
