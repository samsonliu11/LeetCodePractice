package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, waysToReachTarget(6, [][]int{{6, 1}, {3, 2}, {2, 3}}), 7)
	equal(t, waysToReachTarget(5, [][]int{{50, 1}, {50, 2}, {50, 5}}), 4)
	equal(t, waysToReachTarget(18, [][]int{{6, 1}, {3, 2}, {2, 3}}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		target, types := r.between(1, 25), make([][]int, r.between(1, 5))
		for i := range types {
			types[i] = []int{r.between(1, 5), r.between(1, 6)}
		}
		var solve func(i, left int) int
		solve = func(i, left int) int {
			if i == len(types) {
				if left == 0 {
					return 1
				}
				return 0
			}
			total := 0
			for used := 0; used <= types[i][0] && used*types[i][1] <= left; used++ {
				total += solve(i+1, left-used*types[i][1])
			}
			return total
		}
		equal(t, waysToReachTarget(target, types), solve(0, target), target, types)
	}
}

func TestLarge(t *testing.T) {
	types := make([][]int, 50)
	for i := range types {
		types[i] = []int{50, 50}
	}
	equal(t, waysToReachTarget(999, types), 0)
	equal(t, waysToReachTarget(50, types), 50)
	for i := range types {
		types[i][1] = 1
	}
	within(t, 20, func() int { return waysToReachTarget(1000, types) })
}
