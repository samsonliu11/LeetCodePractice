package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countRoutes([]int{2, 3, 6, 8, 4}, 1, 3, 5), 4)
	equal(t, countRoutes([]int{4, 3, 1}, 1, 0, 6), 5)
	equal(t, countRoutes([]int{5, 2, 1}, 0, 2, 3), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(2, 5)
		locations := r.Perm(12)[:n]
		for i := range locations {
			locations[i]++
		}
		start, finish, fuel := r.Intn(n), r.Intn(n), r.between(1, 9)
		var drive func(at, left int) int
		drive = func(at, left int) int {
			total := 0
			if at == finish {
				total = 1
			}
			for next := range n {
				cost := max(locations[at]-locations[next], locations[next]-locations[at])
				if next != at && cost <= left {
					total += drive(next, left-cost)
				}
			}
			return total
		}
		equal(t, countRoutes(locations, start, finish, fuel), drive(start, fuel), locations, start, finish, fuel)
	}
}

func TestLarge(t *testing.T) {
	locations := make([]int, 100)
	for i := range locations {
		locations[i] = 1000000000 - i
	}
	within(t, 100, func() int { return countRoutes(locations, 0, 99, 200) })
	equal(t, countRoutes([]int{1, 1000000000}, 0, 1, 200), 0)
}
