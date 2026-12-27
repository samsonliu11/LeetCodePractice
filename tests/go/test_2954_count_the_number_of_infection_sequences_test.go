package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfSequence(5, []int{0, 4}), 4)
	equal(t, numberOfSequence(4, []int{1}), 3)
}

func TestExhaustive(t *testing.T) {
	for n := 2; n <= 10; n++ {
		ways := make([]int, 1<<n)
		ways[1<<n-1] = 1
		for mask := 1<<n - 2; mask > 0; mask-- {
			for i := range n {
				if mask>>i&1 == 0 && (mask<<1|mask>>1)>>i&1 == 1 {
					ways[mask] += ways[mask|1<<i]
				}
			}
			var sick []int
			for i := range n {
				if mask>>i&1 == 1 {
					sick = append(sick, i)
				}
			}
			equal(t, numberOfSequence(n, sick), ways[mask], n, sick)
		}
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 20, func() int { return numberOfSequence(100000, []int{0}) }), 1)
	equal(t, within(t, 20, func() int { return numberOfSequence(100000, []int{1}) }), 99999)
}
