package solution

import (
	"fmt"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, earliestAndLatest(11, 2, 4), []int{3, 4})
	equal(t, earliestAndLatest(5, 1, 5), []int{1, 1})
}

// rounds plays out every choice of winners.
func rounds(row []int, a, b int, seen map[string]bool, round int, found *[2]int) {
	key := fmt.Sprint(row)
	if seen[key] {
		return
	}
	seen[key] = true
	n := len(row)
	for i := range n / 2 {
		if row[i] == a && row[n-1-i] == b {
			found[0], found[1] = min(found[0], round), max(found[1], round)
			return
		}
	}
	for mask := range 1 << (n / 2) {
		var next []int
		valid := true
		for i := range (n + 1) / 2 {
			winner, loser := row[i], row[n-1-i]
			if i < n/2 && mask>>i&1 == 1 {
				winner, loser = loser, winner
			}
			valid = valid && (winner == loser || loser != a && loser != b)
			next = append(next, winner)
		}
		if valid {
			slices.Sort(next)
			rounds(next, a, b, seen, round+1, found)
		}
	}
}

func TestExhaustive(t *testing.T) {
	for n := 2; n <= 12; n++ {
		row := make([]int, n)
		for i := range row {
			row[i] = i + 1
		}
		for a := 1; a <= n; a++ {
			for b := a + 1; b <= n; b++ {
				found := [2]int{n, 0}
				rounds(row, a, b, map[string]bool{}, 1, &found)
				equal(t, earliestAndLatest(n, a, b), found[:], n, a, b)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	within(t, 400, func() int {
		for a := 1; a <= 28; a++ {
			for b := a + 1; b <= 28; b++ {
				got := earliestAndLatest(28, a, b)
				ok(t, 1 <= got[0] && got[0] <= got[1] && got[1] <= 5, a, b, got)
			}
		}
		return 0
	})
	equal(t, earliestAndLatest(28, 1, 28), []int{1, 1})
	equal(t, earliestAndLatest(28, 1, 2), []int{5, 5})
	equal(t, earliestAndLatest(2, 1, 2), []int{1, 1})
}
