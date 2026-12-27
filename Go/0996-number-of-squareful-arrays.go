// Time: O(2^n * n^2)
// Space: O(2^n * n)
// Topic: Bitmask, Dynamic Programming, Hamiltonian Path

import (
	"math"
	"math/bits"
)

func numSquarefulPerms(nums []int) int {
	n := len(nums)
	adjacent := make([]int, n)
	for i, x := range nums {
		for j, y := range nums {
			if root := int(math.Sqrt(float64(x + y))); i != j && root*root == x+y {
				adjacent[i] |= 1 << j
			}
		}
	}
	// paths[mask][i] counts orders of the indices in mask that end with i.
	paths := make([][]int, 1<<n)
	for mask := range paths {
		paths[mask] = make([]int, n)
		for i := range n {
			before := mask &^ (1 << i)
			if before == mask {
				continue
			}
			if before == 0 {
				paths[mask][i] = 1
			}
			for from := before & adjacent[i]; from > 0; from &= from - 1 {
				paths[mask][i] += paths[before][bits.TrailingZeros(uint(from))]
			}
		}
	}
	total := 0
	for _, count := range paths[1<<n-1] {
		total += count
	}
	// Swapping equal values gives the same permutation.
	copies := map[int]int{}
	for _, x := range nums {
		copies[x]++
		total /= copies[x]
	}
	return total
}
