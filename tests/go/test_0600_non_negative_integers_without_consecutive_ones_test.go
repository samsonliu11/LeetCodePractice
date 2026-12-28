package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, findIntegers(5), 5)
	equal(t, findIntegers(1), 2)
	equal(t, findIntegers(2), 3)
}

func TestExhaustive(t *testing.T) {
	want := 1
	for n := 1; n <= 70000; n++ {
		if n&(n>>1) == 0 {
			want++
		}
		equal(t, findIntegers(n), want, n)
	}
}

func TestLarge(t *testing.T) {
	equal(t, findIntegers(1000000000), 2178309)
	equal(t, findIntegers(1<<29-1), 1346269)
}
