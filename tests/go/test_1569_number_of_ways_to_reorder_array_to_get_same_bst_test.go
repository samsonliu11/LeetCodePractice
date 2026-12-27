package solution

import (
	"fmt"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numOfWays([]int{2, 1, 3}), 1)
	equal(t, numOfWays([]int{3, 4, 5, 1, 2}), 5)
	equal(t, numOfWays([]int{1, 2, 3}), 0)
}

func preorder(nums []int) []int {
	if len(nums) == 0 {
		return nil
	}
	var low, high []int
	for _, v := range nums[1:] {
		if v < nums[0] {
			low = append(low, v)
		} else {
			high = append(high, v)
		}
	}
	return append(append([]int{nums[0]}, preorder(low)...), preorder(high)...)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 6; n++ {
		counts, items := map[string]int{}, make([]int, n)
		for i := range items {
			items[i] = i + 1
		}
		permute(items, func(p []int) { counts[fmt.Sprint(preorder(p))]++ })
		permute(items, func(p []int) { equal(t, numOfWays(p), counts[fmt.Sprint(preorder(p))]-1, p) })
	}
}

// split counts interleavings of the two subtrees directly.
func split(nums []int, choose [][]int) int {
	if len(nums) < 3 {
		return 1
	}
	var low, high []int
	for _, v := range nums[1:] {
		if v < nums[0] {
			low = append(low, v)
		} else {
			high = append(high, v)
		}
	}
	const mod = 1_000_000_007
	return choose[len(nums)-1][len(low)] * split(low, choose) % mod * split(high, choose) % mod
}

func TestLarge(t *testing.T) {
	r := newRandom()
	choose := r.grid(1000, 1000, 0, 0)
	for i := range choose {
		choose[i][0] = 1
		for j := 1; j <= i; j++ {
			choose[i][j] = (choose[i-1][j-1] + choose[i-1][j]) % 1_000_000_007
		}
	}
	for _, n := range []int{50, 999, 1000} {
		nums := r.Perm(n)
		for i := range nums {
			nums[i]++
		}
		equal(t, within(t, 50, func() int { return numOfWays(nums) }), (split(nums, choose)+1_000_000_006)%1_000_000_007)
	}
}
