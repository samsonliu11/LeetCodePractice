package solution

import (
	"fmt"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minSwapsCouples([]int{0, 2, 1, 3}), 1)
	equal(t, minSwapsCouples([]int{3, 2, 0, 1}), 0)
}

// fewest finds the minimum by breadth-first search over arrangements.
func fewest(row []int) int {
	seen := map[string]bool{fmt.Sprint(row): true}
	level := [][]int{row}
	for steps := 0; ; steps++ {
		var next [][]int
		for _, seats := range level {
			done := true
			for i := 0; i < len(seats); i += 2 {
				done = done && seats[i]/2 == seats[i+1]/2
			}
			if done {
				return steps
			}
			for i := range seats {
				for j := range i {
					moved := slices.Clone(seats)
					moved[i], moved[j] = moved[j], moved[i]
					if key := fmt.Sprint(moved); !seen[key] {
						seen[key] = true
						next = append(next, moved)
					}
				}
			}
		}
		level = next
	}
}

func TestExhaustive(t *testing.T) {
	for _, n := range []int{4, 6} {
		items := make([]int, n)
		for i := range items {
			items[i] = i
		}
		count := 0
		permute(items, func(row []int) {
			if count++; count%9 == 0 || n == 4 {
				input := slices.Clone(row)
				equal(t, minSwapsCouples(row), fewest(input), input)
				equal(t, row, input)
			}
		})
	}
}

func TestLarge(t *testing.T) {
	row := make([]int, 60)
	for i := range row {
		row[i] = (i + 1) % 60
	}
	equal(t, minSwapsCouples(row), 29)
	for i := range row {
		row[i] = 59 - i
	}
	equal(t, minSwapsCouples(row), 0)
}
