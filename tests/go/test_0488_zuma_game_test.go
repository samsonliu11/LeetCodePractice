package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findMinStep("WRRBBW", "RB"), -1)
	equal(t, findMinStep("WWRRBBWW", "WRBRW"), 2)
	equal(t, findMinStep("G", "GGGGG"), 2)
}

// fewest inserts every ball at every place and rescans the whole row for groups.
func fewest(board, hand string, memo map[string]int) int {
	if board == "" {
		return 0
	}
	key := board + "/" + hand
	if known, found := memo[key]; found {
		return known
	}
	best := 100
	for h := range len(hand) {
		for i := range len(board) + 1 {
			row := board[:i] + hand[h:h+1] + board[i:]
			for again := true; again; {
				again = false
				for a := 0; a < len(row); {
					b := a
					for b < len(row) && row[b] == row[a] {
						b++
					}
					if b-a >= 3 {
						row, again = row[:a]+row[b:], true
						break
					}
					a = b
				}
			}
			best = min(best, 1+fewest(row, hand[:h]+hand[h+1:], memo))
		}
	}
	memo[key] = best
	return best
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 500 {
		board := r.text(r.between(1, 9), "RYW")
		if strings.Contains(board, "RRR") || strings.Contains(board, "YYY") || strings.Contains(board, "WWW") {
			continue
		}
		hand := r.text(r.between(1, 4), "RYW")
		want := fewest(board, hand, map[string]int{})
		if want >= 100 {
			want = -1
		}
		equal(t, findMinStep(board, hand), want, board, hand)
	}
}

func TestLarge(t *testing.T) {
	// A known case that needs a ball placed inside a pair of another color.
	equal(t, findMinStep("RRWWRRBBRR", "WB"), 2)
	equal(t, findMinStep("RRYGGYYRRYYGGYRR", "GGBBB"), 5)
	equal(t, within(t, 1000, func() int { return findMinStep("RRYYGGBBRRYYGGBB", "RYGBW") }), -1)
	equal(t, within(t, 1000, func() int { return findMinStep("RYGBWRYGBWRYGBWR", "RYGBW") }), -1)
}
