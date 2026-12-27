package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, fullBloomFlowers([][]int{{1, 6}, {3, 7}, {9, 12}, {4, 13}}, []int{2, 3, 7, 11}), []int{1, 2, 2, 2})
	equal(t, fullBloomFlowers([][]int{{1, 10}, {3, 3}}, []int{3, 3, 2}), []int{2, 2, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		flowers, people := make([][]int, r.between(1, 9)), r.ints(6, 1, 12)
		for i := range flowers {
			start := r.between(1, 12)
			flowers[i] = []int{start, r.between(start, 12)}
		}
		want := make([]int, len(people))
		for i, now := range people {
			for _, f := range flowers {
				if f[0] <= now && now <= f[1] {
					want[i]++
				}
			}
		}
		equal(t, fullBloomFlowers(flowers, people), want, flowers, people)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 50000
	flowers := make([][]int, n)
	for i := range flowers {
		flowers[i] = []int{i + 1, 1000000000 - i}
	}
	people := r.ints(n, 1, 1000000000)
	people[0] = 1000000000
	equal(t, within(t, 200, func() []int { return fullBloomFlowers(flowers, people) })[0], 1)
}
