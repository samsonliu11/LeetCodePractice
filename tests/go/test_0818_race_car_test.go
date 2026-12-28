package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, racecar(3), 2)
	equal(t, racecar(6), 5)
}

func TestExhaustive(t *testing.T) {
	// Breadth-first search over (position, speed) covers all targets at once.
	const limit = 400
	type state struct{ position, speed int }
	want := map[int]int{}
	seen := map[state]bool{{0, 1}: true}
	level := []state{{0, 1}}
	for steps := 0; len(want) < limit; steps++ {
		var next []state
		for _, s := range level {
			if _, found := want[s.position]; !found && s.position > 0 && s.position <= limit {
				want[s.position] = steps
			}
			turned := state{s.position, -1}
			if s.speed < 0 {
				turned.speed = 1
			}
			for _, to := range []state{{s.position + s.speed, 2 * s.speed}, turned} {
				if !seen[to] && max(to.position, -to.position) <= 4*limit {
					seen[to] = true
					next = append(next, to)
				}
			}
		}
		level = next
	}
	for target := 1; target <= limit; target++ {
		equal(t, racecar(target), want[target], target)
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 20, func() int { return racecar(8191) }), 13)
	// One step short of a full run costs a reversal, one step back and nothing more.
	equal(t, racecar(8190), 15)
	equal(t, within(t, 20, func() int { return racecar(10000) }), 45)
}
