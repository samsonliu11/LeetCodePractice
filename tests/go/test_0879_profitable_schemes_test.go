package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, profitableSchemes(5, 3, []int{2, 2}, []int{2, 3}), 2)
	equal(t, profitableSchemes(10, 5, []int{2, 3, 5}, []int{6, 7, 8}), 7)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		count := r.between(1, 9)
		n, goal, group, profit := r.between(1, 15), r.between(0, 15), r.ints(count, 1, 6), r.ints(count, 0, 6)
		want := 0
		for mask := range 1 << count {
			members, gained := 0, 0
			for i := range count {
				members += group[i] * (mask >> i & 1)
				gained += profit[i] * (mask >> i & 1)
			}
			if members <= n && gained >= goal {
				want++
			}
		}
		equal(t, profitableSchemes(n, goal, group, profit), want, n, goal, group, profit)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	ones := r.ints(100, 1, 1)
	equal(t, within(t, 100, func() int { return profitableSchemes(100, 100, ones, ones) }), 1)
	power := 1
	for range 100 {
		power = power * 2 % 1_000_000_007
	}
	equal(t, within(t, 100, func() int { return profitableSchemes(100, 0, ones, r.ints(100, 0, 0)) }), power)
}
