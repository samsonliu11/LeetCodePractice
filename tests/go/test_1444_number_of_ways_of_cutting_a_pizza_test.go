package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, ways([]string{"A..", "AAA", "..."}, 3), 3)
	equal(t, ways([]string{"A..", "AA.", "..."}, 3), 1)
	equal(t, ways([]string{"A..", "A..", "..."}, 1), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		pizza := make([]string, r.between(1, 5))
		cols := r.between(1, 5)
		for i := range pizza {
			pizza[i] = r.text(cols, "A..")
		}
		k := r.between(1, 5)
		has := func(rows []string) bool { return strings.Contains(strings.Join(rows, ""), "A") }
		var cut func(rows []string, k int) int
		cut = func(rows []string, k int) int {
			if !has(rows) {
				return 0
			}
			if k == 1 {
				return 1
			}
			total := 0
			for i := 1; i < len(rows); i++ {
				if has(rows[:i]) {
					total += cut(rows[i:], k-1)
				}
			}
			for j := 1; j < len(rows[0]); j++ {
				var left, right []string
				for _, row := range rows {
					left, right = append(left, row[:j]), append(right, row[j:])
				}
				if has(left) {
					total += cut(right, k-1)
				}
			}
			return total
		}
		equal(t, ways(pizza, k), cut(pizza, k), pizza, k)
	}
}

func TestLarge(t *testing.T) {
	pizza := make([]string, 50)
	for i := range pizza {
		pizza[i] = strings.Repeat("A", 50)
	}
	equal(t, ways(pizza, 2), 98)
	equal(t, ways(pizza[:1], 10), 2054455634%1_000_000_007)
	within(t, 50, func() int { return ways(pizza, 10) })
}
