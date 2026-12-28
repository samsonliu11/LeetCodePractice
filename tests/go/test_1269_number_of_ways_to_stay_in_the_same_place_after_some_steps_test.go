package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numWays(3, 2), 4)
	equal(t, numWays(2, 4), 2)
	equal(t, numWays(4, 2), 8)
}

func TestExhaustive(t *testing.T) {
	for size := 1; size <= 6; size++ {
		for steps := 1; steps <= 10; steps++ {
			var walk func(at, left int) int
			walk = func(at, left int) int {
				if at < 0 || at == size {
					return 0
				}
				if left == 0 {
					if at == 0 {
						return 1
					}
					return 0
				}
				return walk(at-1, left-1) + walk(at, left-1) + walk(at+1, left-1)
			}
			equal(t, numWays(steps, size), walk(0, steps), steps, size)
		}
	}
}

func TestLarge(t *testing.T) {
	equal(t, numWays(500, 1), 1)
	want := 1
	for range 499 {
		want = want * 2 % 1000000007
	}
	equal(t, numWays(500, 2), want)
	equal(t, within(t, 20, func() int { return numWays(500, 1000000) }), numWays(500, 251))
}
