package solution

import (
	"fmt"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, slidingPuzzle([][]int{{1, 2, 3}, {4, 0, 5}}), 1)
	equal(t, slidingPuzzle([][]int{{1, 2, 3}, {5, 4, 0}}), -1)
	equal(t, slidingPuzzle([][]int{{4, 1, 2}, {5, 0, 3}}), 5)
}

func TestExhaustive(t *testing.T) {
	// Relax move counts from the solved board over all 720 arrangements.
	var boards [][]int
	index := map[string]int{}
	permute([]int{1, 2, 3, 4, 5, 0}, func(row []int) {
		index[fmt.Sprint(row)] = len(boards)
		boards = append(boards, slices.Clone(row))
	})
	want := make([]int, len(boards))
	for i := range want {
		want[i] = 1000
	}
	want[0] = 0
	for changed := true; changed; {
		changed = false
		for i, row := range boards {
			for a := range 6 {
				for b := range 6 {
					if row[a] != 0 || max(a/3-b/3, b/3-a/3)+max(a%3-b%3, b%3-a%3) != 1 {
						continue
					}
					next := slices.Clone(row)
					next[a], next[b] = next[b], next[a]
					if to := index[fmt.Sprint(next)]; want[i]+1 < want[to] {
						want[to], changed = want[i]+1, true
					}
				}
			}
		}
	}
	reachable := 0
	for i, row := range boards {
		expected := want[i]
		if expected == 1000 {
			expected = -1
		} else {
			reachable++
		}
		equal(t, slidingPuzzle([][]int{row[:3], row[3:]}), expected, row)
	}
	equal(t, reachable, 360)
}
