package solution

import (
	"math/big"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, distinctSequences(4), 184)
	equal(t, distinctSequences(2), 22)
}

func TestExhaustive(t *testing.T) {
	var rolls []int
	var count func(left int) int
	count = func(left int) int {
		if left == 0 {
			return 1
		}
		total := 0
		for x := 1; x <= 6; x++ {
			size := len(rolls)
			if size > 0 && (rolls[size-1] == x || big.NewInt(0).GCD(nil, nil, big.NewInt(int64(x)), big.NewInt(int64(rolls[size-1]))).Int64() != 1) {
				continue
			}
			if size > 1 && rolls[size-2] == x {
				continue
			}
			rolls = append(rolls, x)
			total += count(left - 1)
			rolls = rolls[:size]
		}
		return total
	}
	for n := 1; n <= 8; n++ {
		equal(t, distinctSequences(n), count(n), n)
	}
}

func TestLarge(t *testing.T) {
	// Rolls with equal neighbors merge into the classes {1, 5}, {2, 4}, {3}, {6}; count by class pairs.
	const mod = 1000000007
	size := [4]int{2, 2, 1, 1}
	joined := [4][4]bool{{true, true, true, true}, {true, false, true, false}, {true, true, false, false}, {true, false, false, false}}
	var ways [4][4]int
	for a := range 4 {
		for b := range 4 {
			if joined[a][b] {
				ways[a][b] = size[a] * size[b]
				if a == b {
					ways[a][b] -= size[a]
				}
			}
		}
	}
	for n := 3; n <= 10000; n++ {
		var next [4][4]int
		total := 0
		for a := range 4 {
			for b := range 4 {
				for c := range 4 {
					if joined[b][c] {
						choices := size[c]
						if c == a {
							choices--
						}
						if c == b {
							choices--
						}
						next[b][c] = (next[b][c] + ways[a][b]*max(choices, 0)) % mod
					}
				}
			}
		}
		ways = next
		if n%997 == 0 || n == 10000 {
			for _, row := range ways {
				for _, count := range row {
					total += count
				}
			}
			equal(t, distinctSequences(n), total%mod, n)
		}
	}
	within(t, 20, func() int { return distinctSequences(10000) })
}
