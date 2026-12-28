package solution

import (
	"math/big"
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfStableArrays(1, 1, 2), 2)
	equal(t, numberOfStableArrays(1, 2, 1), 1)
	equal(t, numberOfStableArrays(3, 3, 2), 14)
}

func TestExhaustive(t *testing.T) {
	for zero := 1; zero <= 6; zero++ {
		for one := 1; one <= 6; one++ {
			longest := make([]int, 8)
			for code := range 1 << (zero + one) {
				if bits.OnesCount(uint(code)) != one {
					continue
				}
				run, most := 0, 0
				for i := range zero + one {
					if i > 0 && code>>i&1 != code>>(i-1)&1 {
						run = 0
					}
					run++
					most = max(most, run)
				}
				longest[most]++
			}
			want := 0
			for limit := 1; limit < 8; limit++ {
				want += longest[limit]
				equal(t, numberOfStableArrays(zero, one, limit), want, zero, one, limit)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	const mod = 1000000007
	n := 1000
	equal(t, numberOfStableArrays(n, n, 1), 2)
	equal(t, numberOfStableArrays(n, 1, 499), 0)
	equal(t, numberOfStableArrays(n, 1, 500), 1)
	// Without a real limit every arrangement counts.
	all := new(big.Int).Binomial(2000, 1000)
	equal(t, numberOfStableArrays(n, n, n), int(all.Mod(all, big.NewInt(mod)).Int64()))
	for _, limit := range []int{2, 3, 30} {
		want := table(300, 200, limit)
		equal(t, numberOfStableArrays(300, 200, limit), want, limit)
		equal(t, numberOfStableArrays(200, 300, limit), want, limit)
		within(t, 60, func() int { return numberOfStableArrays(n, n, limit) })
	}
}

// table appends whole blocks; ways[last][i][j] ends in a block of last.
func table(zero, one, limit int) int {
	ways := [2][][]int{}
	for last := range ways {
		ways[last] = make([][]int, zero+1)
		for i := range ways[last] {
			ways[last][i] = make([]int, one+1)
		}
	}
	ways[0][0][0], ways[1][0][0] = 1, 1
	for i := range zero + 1 {
		for j := range one + 1 {
			for size := 1; size <= limit; size++ {
				if size <= i {
					ways[0][i][j] += ways[1][i-size][j]
				}
				if size <= j {
					ways[1][i][j] += ways[0][i][j-size]
				}
			}
			ways[0][i][j] %= 1000000007
			ways[1][i][j] %= 1000000007
		}
	}
	return (ways[0][zero][one] + ways[1][zero][one]) % 1000000007
}
