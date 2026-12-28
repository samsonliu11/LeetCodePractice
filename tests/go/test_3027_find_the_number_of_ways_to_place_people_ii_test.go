package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfPairs([][]int{{1, 1}, {2, 2}, {3, 3}}), 0)
	equal(t, numberOfPairs([][]int{{6, 2}, {4, 4}, {2, 6}}), 2)
	equal(t, numberOfPairs([][]int{{3, 1}, {1, 3}, {1, 1}}), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		side := r.between(2, 5)
		scale := 1000000000 / 2
		var points [][]int
		for _, code := range r.Perm(side * side)[:r.between(2, min(9, side*side))] {
			points = append(points, []int{(code/side - 2) * scale, (code%side - 2) * scale})
		}
		want := 0
		for i, a := range points {
			for j, b := range points {
				if i == j || a[0] > b[0] || a[1] < b[1] {
					continue
				}
				inside := 0
				for _, p := range points {
					if a[0] <= p[0] && p[0] <= b[0] && b[1] <= p[1] && p[1] <= a[1] {
						inside++
					}
				}
				if inside == 2 {
					want++
				}
			}
		}
		equal(t, numberOfPairs(points), want, points)
	}
}

func TestLarge(t *testing.T) {
	falling, rising := make([][]int, 1000), make([][]int, 1000)
	for i := range 1000 {
		falling[i], rising[i] = []int{i, -i}, []int{i, i}
	}
	equal(t, within(t, 100, func() int { return numberOfPairs(falling) }), 999)
	equal(t, within(t, 100, func() int { return numberOfPairs(rising) }), 0)
}
