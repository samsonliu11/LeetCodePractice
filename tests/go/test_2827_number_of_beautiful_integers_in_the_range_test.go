package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfBeautifulIntegers(10, 20, 3), 2)
	equal(t, numberOfBeautifulIntegers(1, 10, 1), 1)
	equal(t, numberOfBeautifulIntegers(5, 5, 2), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 600 {
		limit := r.pick(30, 1200, 20000)
		a, b, k, want := r.between(1, limit), r.between(1, limit), r.between(1, 20), 0
		a, b = min(a, b), max(a, b)
		for x := a; x <= b; x++ {
			balance := 0
			for rest := x; rest > 0; rest /= 10 {
				balance += 1 - 2*(rest%2)
			}
			if balance == 0 && x%k == 0 {
				want++
			}
		}
		equal(t, numberOfBeautifulIntegers(a, b, k), want, a, b, k)
	}
}

func TestLarge(t *testing.T) {
	// Numbers of 2m digits with m odd ones: C(2m, m) * 5^(2m) without those starting with 0.
	want := 0
	choose := []int{1, 2, 6, 20, 70}
	for m, power := 1, 25; m <= 4; m, power = m+1, power*25 {
		want += choose[m] * power * 9 / 10
	}
	equal(t, within(t, 10, func() int { return numberOfBeautifulIntegers(1, 1000000000, 1) }), want)
	equal(t, numberOfBeautifulIntegers(1000000000, 1000000000, 20), 0)
}
