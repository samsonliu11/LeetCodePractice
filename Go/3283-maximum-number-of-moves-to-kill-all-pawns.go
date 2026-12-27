// Time: O(p * s^2 + 2^p * p^2), where p is the number of pawns and s = 50 the board size
// Space: O(s^2 + 2^p * p)
// Topic: Breadth-First Search, Bitmask, Game Theory

import (
	"math/bits"
	"slices"
)

func maxMoves(kx int, ky int, positions [][]int) int {
	const side = 50
	n := len(positions)
	stops := append(slices.Clone(positions), []int{kx, ky})
	distance := make([][]int, n)
	for i, pawn := range positions {
		var moves [side][side]int
		queue := [][2]int{{pawn[0], pawn[1]}}
		moves[pawn[0]][pawn[1]] = 1
		for head := 0; head < len(queue); head++ {
			x, y := queue[head][0], queue[head][1]
			for _, d := range [][2]int{{1, 2}, {2, 1}, {-1, 2}, {-2, 1}, {1, -2}, {2, -1}, {-1, -2}, {-2, -1}} {
				a, b := x+d[0], y+d[1]
				if a >= 0 && a < side && b >= 0 && b < side && moves[a][b] == 0 {
					moves[a][b] = moves[x][y] + 1
					queue = append(queue, [2]int{a, b})
				}
			}
		}
		for _, stop := range stops {
			distance[i] = append(distance[i], moves[stop[0]][stop[1]]-1)
		}
	}
	// total[mask][at] is the result of the game once the pawns in mask are gone; stop n is the start.
	total := make([][]int, 1<<n)
	for mask := 1<<n - 1; mask >= 0; mask-- {
		total[mask] = make([]int, n+1)
		if mask == 1<<n-1 {
			continue
		}
		alice := bits.OnesCount(uint(mask))%2 == 0
		for at := range n + 1 {
			result := -1
			for next := range n {
				if mask>>next&1 == 1 {
					continue
				}
				moves := distance[next][at] + total[mask|1<<next][next]
				if result < 0 || alice && moves > result || !alice && moves < result {
					result = moves
				}
			}
			total[mask][at] = result
		}
	}
	return total[0][n]
}
