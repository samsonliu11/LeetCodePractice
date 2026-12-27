package solution

import (
	"strings"
	"testing"
)

// verify replays the moves, since any valid sequence is accepted.
func verify(t *testing.T, stamp, target string, possible bool) {
	t.Helper()
	moves := movesToStamp(stamp, target)
	equal(t, len(moves) > 0, possible, stamp, target)
	if !possible {
		return
	}
	s := []byte(strings.Repeat("?", len(target)))
	for _, at := range moves {
		ok(t, at >= 0 && at+len(stamp) <= len(target), moves)
		copy(s[at:], stamp)
	}
	equal(t, string(s), target, stamp, moves)
	ok(t, len(moves) <= 10*len(target))
}

func TestExamples(t *testing.T) {
	verify(t, "abc", "ababc", true)
	verify(t, "abca", "aabcaca", true)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 300; round++ {
		stamp, n := r.text(r.between(1, 4), "abc"), r.between(4, 7)
		start := strings.Repeat("?", n)
		reachable, queue := map[string]bool{start: true}, []string{start}
		for len(queue) > 0 {
			s := queue[0]
			queue = queue[1:]
			for at := 0; at+len(stamp) <= n; at++ {
				next := s[:at] + stamp + s[at+len(stamp):]
				if !reachable[next] {
					reachable[next] = true
					queue = append(queue, next)
				}
			}
		}
		for s := range reachable {
			if !strings.Contains(s, "?") {
				verify(t, stamp, s, true)
			}
		}
		for range 20 {
			s := r.text(n, "abc")
			verify(t, stamp, s, reachable[s])
		}
	}
}

func TestLarge(t *testing.T) {
	verify(t, strings.Repeat("a", 500), strings.Repeat("a", 1000), true)
	within(t, 100, func() []int { return movesToStamp(strings.Repeat("a", 499)+"b", strings.Repeat("a", 999)+"b") })
	verify(t, "ab", strings.Repeat("a", 999)+"b", true)
}
