package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximumRobots([]int{3, 6, 1, 3, 4}, []int{2, 1, 3, 4, 5}, int64(25)), 3)
	equal(t, maximumRobots([]int{11, 12, 19}, []int{10, 8, 7}, int64(19)), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 4000; round++ {
		n := r.between(1, 12)
		charge, running, budget, want := r.ints(n, 1, 20), r.ints(n, 1, r.pick(3, 9)), r.between(1, r.pick(20, 300)), 0
		for i := range n {
			highest, sum := 0, 0
			for j := i; j < n; j++ {
				highest, sum = max(highest, charge[j]), sum+running[j]
				if highest+(j-i+1)*sum <= budget {
					want = max(want, j-i+1)
				}
			}
		}
		equal(t, maximumRobots(charge, running, int64(budget)), want, charge, running, budget)
	}
}

func TestLarge(t *testing.T) {
	const n = 50000
	costs := newRandom().ints(n, 100000, 100000)
	equal(t, within(t, 20, func() int { return maximumRobots(costs, costs, 1000000000000000) }), n)
	equal(t, maximumRobots(costs, costs, 199999), 0)
}
