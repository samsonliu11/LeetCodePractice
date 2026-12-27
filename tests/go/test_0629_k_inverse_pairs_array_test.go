package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, kInversePairs(3, 0), 1)
	equal(t, kInversePairs(3, 1), 2)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 8; n++ {
		counts, items := make([]int, 40), make([]int, n)
		for i := range items {
			items[i] = i
		}
		permute(items, func(p []int) {
			pairs := 0
			for i := range p {
				for j := range i {
					if p[j] > p[i] {
						pairs++
					}
				}
			}
			counts[pairs]++
		})
		for k, want := range counts {
			equal(t, kInversePairs(n, k), want, n, k)
		}
	}
}

func TestLarge(t *testing.T) {
	equal(t, kInversePairs(1000, 0), 1)
	equal(t, kInversePairs(1000, 1), 999)
	equal(t, kInversePairs(1000, 2), 1000*999/2-1)
	equal(t, kInversePairs(1, 1000), 0)
	within(t, 50, func() int { return kInversePairs(1000, 1000) })
}
