package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, stoneGameV([]int{6, 2, 3, 4, 5, 5}), 18)
	equal(t, stoneGameV([]int{7, 7, 7, 7, 7, 7, 7}), 28)
	equal(t, stoneGameV([]int{4}), 0)
}

func play(row []int) int {
	best, left, sum := 0, 0, 0
	for _, x := range row {
		sum += x
	}
	for i := 1; i < len(row); i++ {
		left += row[i-1]
		if 2*left <= sum {
			best = max(best, left+play(row[:i]))
		}
		if 2*left >= sum {
			best = max(best, sum-left+play(row[i:]))
		}
	}
	return best
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2500 {
		row := r.ints(r.between(1, 11), 1, r.pick(1, 3, 10, 1000000))
		equal(t, stoneGameV(row), play(row), row)
	}
}

func TestLarge(t *testing.T) {
	row := make([]int, 500)
	for i := range row {
		row[i] = 1000000
	}
	// 500 -> 250 -> 125 -> 62 -> 31 -> 15 -> 7 -> 3 -> 1
	equal(t, within(t, 50, func() int { return stoneGameV(row) }), 494000000)
	row = row[:20]
	for i := range row {
		row[i] = 1 << i
	}
	equal(t, stoneGameV(row), 1<<19-1+play(row[:19]))
}
