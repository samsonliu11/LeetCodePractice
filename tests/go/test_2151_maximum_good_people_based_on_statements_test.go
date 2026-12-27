package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximumGood([][]int{{2, 1, 2}, {1, 2, 2}, {2, 0, 2}}), 2)
	equal(t, maximumGood([][]int{{2, 0}, {0, 2}}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(2, 6)
		statements := r.grid(n, n, 0, 2)
		for i := range n {
			statements[i][i] = 2
			for j := range n {
				if r.Intn(2) == 0 {
					statements[i][j] = 2
				}
			}
		}
		good, want := make([]bool, n), 0
		var label func(i, count int)
		label = func(i, count int) {
			if i < n {
				good[i] = false
				label(i+1, count)
				good[i] = true
				label(i+1, count+1)
				return
			}
			for a, row := range statements {
				for b, s := range row {
					if good[a] && s < 2 && good[b] != (s == 1) {
						return
					}
				}
			}
			want = max(want, count)
		}
		label(0, 0)
		equal(t, maximumGood(statements), want, statements)
	}
}

func TestLarge(t *testing.T) {
	silent := newRandom().grid(15, 15, 2, 2)
	equal(t, within(t, 50, func() int { return maximumGood(silent) }), 15)
	for i := range 15 {
		for j := range 15 {
			if i != j {
				silent[i][j] = 0
			}
		}
	}
	equal(t, within(t, 50, func() int { return maximumGood(silent) }), 1)
}
