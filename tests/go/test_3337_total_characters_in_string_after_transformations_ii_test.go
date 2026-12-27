package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, lengthAfterTransformations("abcyy", 2, []int{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2}), 7)
	equal(t, lengthAfterTransformations("azbk", 1, []int{2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}), 8)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 400; round++ {
		s, nums, steps := r.text(r.between(1, 8), "abcdefghijklmnopqrstuvwxyz"), r.ints(26, 1, r.pick(2, 25)), r.between(1, 60)
		var counts [26]int
		for _, c := range s {
			counts[c-'a']++
		}
		for range steps {
			var next [26]int
			for c, count := range counts {
				for d := 1; d <= nums[c]; d++ {
					next[(c+d)%26] = (next[(c+d)%26] + count) % 1_000_000_007
				}
			}
			counts = next
		}
		want := 0
		for _, count := range counts {
			want += count
		}
		equal(t, lengthAfterTransformations(s, steps, nums), want%1_000_000_007, s, steps, nums)
	}
}

func TestLarge(t *testing.T) {
	const mod = 1_000_000_007
	r := newRandom()
	power, base := 1, 25
	for e := 1000000000; e > 0; e >>= 1 {
		if e&1 == 1 {
			power = power * base % mod
		}
		base = base * base % mod
	}
	s := strings.Repeat("z", 100000)
	equal(t, within(t, 50, func() int { return lengthAfterTransformations(s, 1000000000, r.ints(26, 25, 25)) }), power*100000%mod)
	equal(t, lengthAfterTransformations(s, 1000000000, r.ints(26, 1, 1)), 100000)
}
