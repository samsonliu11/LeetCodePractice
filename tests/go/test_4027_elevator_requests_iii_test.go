package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, elevatorRequests(9, 0, [][]int{{0, 8}, {6, 5}}), int64(9))
	equal(t, elevatorRequests(8, 5, [][]int{{1, 7}, {7, 3}}), int64(7))
	equal(t, elevatorRequests(7, 3, [][]int{{0, 5}, {0, 1}, {6, 3}}), int64(8))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 8)
		start, requests := r.Intn(n), make([][]int, r.between(1, 5))
		for i := range requests {
			requests[i] = []int{r.between(0, 12), r.Intn(n)}
		}
		// Simulate every reachable (floor, open requests) pair second by second.
		type state struct{ floor, open int }
		current := map[state]bool{{start, 1<<len(requests) - 1}: true}
		want := int64(0)
		for done := false; !done; want++ {
			next := map[state]bool{}
			for s := range current {
				for i, q := range requests {
					if q[1] == s.floor && int64(q[0]) <= want {
						s.open &^= 1 << i
					}
				}
				done = done || s.open == 0
				for floor := max(s.floor-1, 0); floor <= min(s.floor+1, n-1); floor++ {
					next[state{floor, s.open}] = true
				}
			}
			current = next
		}
		equal(t, elevatorRequests(n, start, requests), want-1, n, start, requests)
	}
}

func TestLarge(t *testing.T) {
	requests := make([][]int, 16)
	for i := range requests {
		requests[i] = []int{1000000000, i % 2 * 999999999}
	}
	equal(t, within(t, 50, func() int64 { return elevatorRequests(1000000000, 0, requests) }), int64(1999999999))
	equal(t, elevatorRequests(1, 0, [][]int{{0, 0}}), int64(0))
}
