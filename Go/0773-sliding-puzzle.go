// Time: O((mn)!), 720 boards here
// Space: O((mn)!)
// Topic: Matrix, Breadth-First Search

import "slices"

func slidingPuzzle(board [][]int) int {
	type state [6]int8
	var start state
	for i := range start {
		start[i] = int8(board[i/3][i%3])
	}
	solved := state{1, 2, 3, 4, 5, 0}
	neighbors := [6][]int{{1, 3}, {0, 2, 4}, {1, 5}, {0, 4}, {1, 3, 5}, {2, 4}}
	moves := map[state]int{start: 0}
	queue := []state{start}
	for head := 0; head < len(queue); head++ {
		at := queue[head]
		if at == solved {
			return moves[at]
		}
		empty := slices.Index(at[:], 0)
		for _, i := range neighbors[empty] {
			next := at
			next[empty], next[i] = next[i], next[empty]
			if _, seen := moves[next]; !seen {
				moves[next] = moves[at] + 1
				queue = append(queue, next)
			}
		}
	}
	return -1
}
