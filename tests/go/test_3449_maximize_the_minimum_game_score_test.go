package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxScore([]int{2, 4}, 3), int64(4))
	equal(t, maxScore([]int{1, 2, 3}, 5), int64(2))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 600; round++ {
		points, m := r.ints(r.between(2, 5), 1, r.pick(3, 9)), r.between(1, 12)
		want := 0
		score := make([]int, len(points))
		var move func(at, left int)
		move = func(at, left int) {
			want = max(want, slices.Min(score))
			if left == 0 {
				return
			}
			for _, next := range []int{at - 1, at + 1} {
				if next >= 0 && next < len(points) {
					score[next] += points[next]
					move(next, left-1)
					score[next] -= points[next]
				}
			}
		}
		move(-1, m)
		equal(t, maxScore(points, m), int64(want), points, m)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 300, func() int64 { return maxScore([]int{1000000, 1000000}, 1000000000) }), int64(500000000000000))
	many := r.ints(50000, 1, 1000000)
	within(t, 300, func() int64 { return maxScore(many, 1000000000) })
	equal(t, maxScore(many, 49998), int64(0))
}
