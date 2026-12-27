// Time: O(log^2 n)
// Space: O(1)
// Topic: Math, Integer Roots

import (
	"math"
	"math/bits"
	"strconv"
)

func smallestGoodBase(n string) string {
	value, _ := strconv.Atoi(n)
	// More digits mean a smaller base. For m+1 digits k^m < value < (k+1)^m, so k is the floor
	// of the m-th root; the neighbors guard against rounding.
	for m := bits.Len(uint(value)) - 1; m > 1; m-- {
		root := int(math.Pow(float64(value), 1/float64(m)))
		for k := max(2, root-1); k <= root+1; k++ {
			sum := 1
			for i := 0; i < m && sum <= value; i++ {
				if sum > (value-1)/k {
					sum = value + 1
				} else {
					sum = sum*k + 1
				}
			}
			if sum == value {
				return strconv.Itoa(k)
			}
		}
	}
	return strconv.Itoa(value - 1)
}
