package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumOneBitOperations(3), 2)
	equal(t, minimumOneBitOperations(6), 4)
}

func TestExhaustive(t *testing.T) {
	const width = 14
	steps, queue := map[int]int{0: 0}, []int{0}
	for len(queue) > 0 {
		x := queue[0]
		queue = queue[1:]
		moves := []int{x ^ 1}
		if x > 0 {
			if lowest := bits.TrailingZeros(uint(x)); lowest+1 < width {
				moves = append(moves, x^2<<lowest)
			}
		}
		for _, next := range moves {
			if _, seen := steps[next]; !seen {
				steps[next] = steps[x] + 1
				queue = append(queue, next)
			}
		}
	}
	equal(t, len(steps), 1<<width)
	for n, want := range steps {
		equal(t, minimumOneBitOperations(n), want, n)
	}
}

func TestLarge(t *testing.T) {
	equal(t, minimumOneBitOperations(1<<29), 1<<30-1)
	n := 1000000000
	code := minimumOneBitOperations(n)
	equal(t, code^code>>1, n)
}
