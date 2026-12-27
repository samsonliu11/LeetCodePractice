package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxTotalFruits([][]int{{2, 8}, {6, 3}, {8, 6}}, 5, 4), 9)
	equal(t, maxTotalFruits([][]int{{0, 9}, {4, 1}, {5, 7}, {6, 2}, {7, 4}, {10, 9}}, 5, 4), 14)
	equal(t, maxTotalFruits([][]int{{0, 3}, {6, 4}, {8, 5}}, 3, 2), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		var fruits [][]int
		amount := map[int]int{}
		for position := range 14 {
			if r.Intn(2) == 0 {
				amount[position] = r.between(1, 9)
				fruits = append(fruits, []int{position, amount[position]})
			}
		}
		if len(fruits) == 0 {
			continue
		}
		start, k, want := r.Intn(14), r.between(0, 16), 0
		// Walk one way, then turn around at most once.
		for first := 0; first <= k; first++ {
			for _, side := range []int{1, -1} {
				turn := start + side*first
				end := turn - side*(k-first)
				sum := 0
				for position, a := range amount {
					if min(start, turn, end) <= position && position <= max(start, turn, end) {
						sum += a
					}
				}
				want = max(want, sum)
			}
		}
		equal(t, maxTotalFruits(fruits, start, k), want, fruits, start, k)
	}
}

func TestLarge(t *testing.T) {
	fruits := make([][]int, 100000)
	for i := range fruits {
		fruits[i] = []int{2 * i, 10000}
	}
	equal(t, within(t, 20, func() int { return maxTotalFruits(fruits, 0, 200000) }), 1000000000)
	equal(t, maxTotalFruits(fruits, 200000, 0), 0)
	equal(t, maxTotalFruits(fruits, 100000, 0), 10000)
}
