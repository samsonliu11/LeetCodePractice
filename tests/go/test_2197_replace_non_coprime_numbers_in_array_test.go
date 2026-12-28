package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, replaceNonCoprimes([]int{6, 4, 3, 2, 7, 6, 2}), []int{12, 7, 6})
	equal(t, replaceNonCoprimes([]int{2, 2, 1, 1, 3, 3, 3}), []int{2, 1, 1, 3})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		nums := r.ints(r.between(1, 9), 1, r.pick(4, 12, 30))
		// Merge a random pair as long as there is one.
		row := slices.Clone(nums)
		for {
			var spots []int
			for i := 1; i < len(row); i++ {
				for d := 2; d <= min(row[i-1], row[i]); d++ {
					if row[i-1]%d == 0 && row[i]%d == 0 {
						spots = append(spots, i)
						break
					}
				}
			}
			if len(spots) == 0 {
				break
			}
			i := spots[r.Intn(len(spots))]
			lcm := row[i]
			for lcm%row[i-1] != 0 {
				lcm += row[i]
			}
			row = slices.Replace(row, i-1, i+1, lcm)
		}
		equal(t, replaceNonCoprimes(nums), row, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = []int{2, 3, 5, 7}[i*4/n]
	}
	nums[n-1] = 210
	equal(t, within(t, 50, func() []int { return replaceNonCoprimes(nums) }), []int{210})
	for i := range nums {
		nums[i] = 2 + i%2
	}
	equal(t, within(t, 50, func() []int { return replaceNonCoprimes(nums) }), nums)
}
