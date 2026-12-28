package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, dieSimulator(2, []int{1, 1, 2, 2, 2, 3}), 34)
	equal(t, dieSimulator(2, []int{1, 1, 1, 1, 1, 1}), 30)
	equal(t, dieSimulator(3, []int{1, 1, 1, 2, 2, 3}), 181)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 60 {
		n, limits := r.between(1, 6), r.ints(6, 1, 4)
		var roll func(left, last, run int) int
		roll = func(left, last, run int) int {
			if left == 0 {
				return 1
			}
			count := 0
			for face := range 6 {
				if face != last {
					count += roll(left-1, face, 1)
				} else if run < limits[face] {
					count += roll(left-1, face, run+1)
				}
			}
			return count
		}
		equal(t, dieSimulator(n, limits), roll(n, -1, 0), n, limits)
	}
}

func TestLarge(t *testing.T) {
	want := 6
	for range 4999 {
		want = want * 5 % 1000000007
	}
	equal(t, within(t, 20, func() int { return dieSimulator(5000, []int{1, 1, 1, 1, 1, 1}) }), want)
	want = 1
	for range 15 {
		want = want * 6 % 1000000007
	}
	equal(t, dieSimulator(15, []int{15, 15, 15, 15, 15, 15}), want)
}
