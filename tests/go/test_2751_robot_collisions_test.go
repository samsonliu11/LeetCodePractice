package solution

import (
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, survivedRobotsHealths([]int{5, 4, 3, 2, 1}, []int{2, 17, 9, 15, 10}, "RRRRR"), []int{2, 17, 9, 15, 10})
	equal(t, survivedRobotsHealths([]int{3, 5, 2, 6}, []int{10, 10, 15, 12}, "RLRL"), []int{14})
	equal(t, survivedRobotsHealths([]int{1, 2, 5, 6}, []int{10, 10, 11, 11}, "RLRL"), []int{})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 8)
		positions, healths, directions := r.Perm(12)[:n], r.ints(n, 1, 5), r.text(n, "LR")
		for i := range positions {
			positions[i]++
		}
		// Move everybody by half steps, so that meetings happen at equal places.
		place, health := make([]int, n), slices.Clone(healths)
		for i := range place {
			place[i] = 2 * positions[i]
		}
		for range 30 {
			for i := range place {
				if directions[i] == 'L' {
					place[i]--
				} else {
					place[i]++
				}
			}
			for i := range place {
				for j := range i {
					if place[i] != place[j] || health[i] == 0 || health[j] == 0 {
						continue
					}
					switch a, b := health[i], health[j]; {
					case a == b:
						health[i], health[j] = 0, 0
					case a > b:
						health[i], health[j] = a-1, 0
					default:
						health[i], health[j] = 0, b-1
					}
				}
			}
		}
		want := []int{}
		for _, h := range health {
			if h > 0 {
				want = append(want, h)
			}
		}
		equal(t, survivedRobotsHealths(positions, healths, directions), want, positions, healths, directions)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	positions, healths := make([]int, n), make([]int, n)
	for i := range positions {
		positions[i], healths[i] = 1000000000-i, 1
	}
	healths[0] = 1000000000
	directions := "L" + strings.Repeat("R", n-1)
	equal(t, within(t, 80, func() []int { return survivedRobotsHealths(positions, healths, directions) }), []int{1000000000 - n + 1})
	healths[0] = 1
	equal(t, len(survivedRobotsHealths(positions, healths, directions)), n-2)
}
