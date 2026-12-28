package solution

import (
	"math/bits"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minDeletionSize([]string{"babca", "bbazb"}), 3)
	equal(t, minDeletionSize([]string{"edcba"}), 4)
	equal(t, minDeletionSize([]string{"ghi", "def", "abc"}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		n, m := r.between(1, 3), r.between(1, 9)
		rows := make([]string, n)
		for i := range rows {
			rows[i] = r.text(m, "abc")
		}
		want := m
		for mask := range 1 << m {
			sortedRows := true
			for _, row := range rows {
				last := byte(0)
				for j := range m {
					if mask>>j&1 == 0 {
						sortedRows = sortedRows && row[j] >= last
						last = row[j]
					}
				}
			}
			if sortedRows {
				want = min(want, bits.OnesCount(uint(mask)))
			}
		}
		equal(t, minDeletionSize(rows), want, rows)
	}
}

func TestLarge(t *testing.T) {
	rows := make([]string, 100)
	for i := range rows {
		rows[i] = strings.Repeat("z", 100)
	}
	equal(t, within(t, 50, func() int { return minDeletionSize(rows) }), 0)
	rows[99] = strings.Repeat("zyxwvutsrqponmlkjihgfedcba", 4)[:100]
	equal(t, within(t, 50, func() int { return minDeletionSize(rows) }), 96)
}
