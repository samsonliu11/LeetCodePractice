package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, longestBalanced([]int{2, 5, 4, 3}), 4)
	equal(t, longestBalanced([]int{3, 2, 2, 5, 4}), 5)
	equal(t, longestBalanced([]int{1, 2, 3, 2}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		nums := r.ints(r.between(1, 16), 1, r.pick(3, 6, 20))
		want := 0
		for left := range nums {
			var seen [2]map[int]bool
			seen[0], seen[1] = map[int]bool{}, map[int]bool{}
			for right := left; right < len(nums); right++ {
				seen[nums[right]%2][nums[right]] = true
				if len(seen[0]) == len(seen[1]) {
					want = max(want, right-left+1)
				}
			}
		}
		equal(t, longestBalanced(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = i + 1
	}
	equal(t, within(t, 200, func() int { return longestBalanced(nums) }), n)
	for i := range nums {
		nums[i] = 2 * (i%50000 + 1)
	}
	equal(t, within(t, 200, func() int { return longestBalanced(nums) }), 0)
	nums[n-1] = 1
	equal(t, longestBalanced(nums), 2)
}
