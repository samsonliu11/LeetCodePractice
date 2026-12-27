package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findPermutation([]int{1, 0, 2}), []int{0, 1, 2})
	equal(t, findPermutation([]int{0, 2, 1}), []int{0, 2, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 300; round++ {
		n := r.between(2, 7)
		nums, items := r.Perm(n), make([]int, n)
		for i := range items {
			items[i] = i
		}
		var want []int
		least := 1 << 30
		permute(items, func(p []int) {
			score := 0
			for i := range p {
				d := p[i] - nums[p[(i+1)%n]]
				score += max(d, -d)
			}
			if score < least || score == least && slices.Compare(p, want) < 0 {
				least, want = score, slices.Clone(p)
			}
		})
		equal(t, findPermutation(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	identity := make([]int, 14)
	for i := range identity {
		identity[i] = i
	}
	got := within(t, 200, func() []int { return findPermutation(identity) })
	equal(t, got, identity)
}
