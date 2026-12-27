package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countCoprime([][]int{{1, 2}, {3, 4}}), 3)
	equal(t, countCoprime([][]int{{2, 2}, {2, 2}}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1000; round++ {
		mat, want := r.grid(r.between(1, 4), r.between(1, 5), 1, r.pick(6, 30, 150)), 0
		var pick func(row, g int)
		pick = func(row, g int) {
			if row == len(mat) {
				if g == 1 {
					want++
				}
				return
			}
			for _, x := range mat[row] {
				a, b := g, x
				for b > 0 {
					a, b = b, a%b
				}
				pick(row+1, a)
			}
		}
		pick(0, 0)
		equal(t, countCoprime(mat), want, mat)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	power := 1
	for range 150 {
		power = power * 150 % 1_000_000_007
	}
	equal(t, within(t, 50, func() int { return countCoprime(r.grid(150, 150, 1, 1)) }), power)
	equal(t, countCoprime(r.grid(150, 150, 150, 150)), 0)
	within(t, 50, func() int { return countCoprime(r.grid(150, 150, 1, 150)) })
}
