package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, isReachable(6, 9), false)
	equal(t, isReachable(4, 7), true)
}

func TestExhaustive(t *testing.T) {
	// Search all points reachable inside a box; intermediate values may exceed the targets.
	const side, targets = 600, 60
	seen := map[[2]int]bool{{1, 1}: true}
	queue := [][2]int{{1, 1}}
	for len(queue) > 0 {
		x, y := queue[0][0], queue[0][1]
		queue = queue[1:]
		for _, next := range [][2]int{{x, y - x}, {x - y, y}, {2 * x, y}, {x, 2 * y}} {
			if min(next[0], next[1]) > 0 && max(next[0], next[1]) <= side && !seen[next] {
				seen[next] = true
				queue = append(queue, next)
			}
		}
	}
	for x := 1; x <= targets; x++ {
		for y := 1; y <= targets; y++ {
			equal(t, isReachable(x, y), seen[[2]int{x, y}], x, y)
		}
	}
}

func TestLarge(t *testing.T) {
	equal(t, isReachable(1000000000, 1000000000), false)
	equal(t, isReachable(1<<29, 1<<28), true)
	equal(t, isReachable(999999999, 1000000000), true)
}
