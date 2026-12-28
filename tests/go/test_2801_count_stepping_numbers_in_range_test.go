package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countSteppingNumbers("1", "11"), 10)
	equal(t, countSteppingNumbers("90", "101"), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	stepping := func(x int) bool {
		for ; x >= 10; x /= 10 {
			if d := x%10 - x/10%10; d != 1 && d != -1 {
				return false
			}
		}
		return true
	}
	for range 1000 {
		limit := r.pick(30, 1200, 20000)
		a, b, want := r.between(1, limit), r.between(1, limit), 0
		a, b = min(a, b), max(a, b)
		for x := a; x <= b; x++ {
			if stepping(x) {
				want++
			}
		}
		equal(t, countSteppingNumbers(strconv.Itoa(a), strconv.Itoa(b)), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	nines := strings.Repeat("9", 100)
	total := within(t, 10, func() int { return countSteppingNumbers("1", nines) })
	// The range splits at any number.
	for _, size := range []int{1, 2, 50, 99, 100} {
		ten := "1" + strings.Repeat("0", size-1)
		left := 0
		if size > 1 {
			left = countSteppingNumbers("1", strings.Repeat("9", size-1))
		}
		equal(t, (left+countSteppingNumbers(ten, nines))%1000000007, total, size)
	}
	high := strings.Repeat("98", 50)
	equal(t, countSteppingNumbers(high, high), 1)
	equal(t, countSteppingNumbers(high, nines), 1)
	equal(t, countSteppingNumbers(nines, nines), 0)
}
