package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minCost("hello", "world", [][]string{{"he", "wo"}, {"llo", "rld"}}, []int{3, 4}), 7)
	equal(t, minCost("cat", "dog", [][]string{{"c*t", "dog"}}, []int{2}), 3)
	equal(t, minCost("test", "next", [][]string{{"*e*t", "next"}}, []int{4}), 6)
	equal(t, minCost("ab", "bc", [][]string{{"a*", "bd"}}, []int{9}), -1)
	equal(t, minCost("same", "same", [][]string{{"s", "s"}}, []int{1}), 0)
	// A position cannot be rewritten twice.
	equal(t, minCost("a", "c", [][]string{{"a", "b"}, {"b", "c"}}, []int{1, 1}), -1)
}

// reference tries every application in every order, tracking the text and the used positions.
func reference(source, target string, rules [][]string, costs []int) int {
	type state struct {
		text string
		used int
	}
	reached := map[state]int{{source, 0}: 0}
	// Each application uses new positions, so states settle in order of their used count.
	pending := []state{{source, 0}}
	for len(pending) > 0 {
		s := pending[0]
		pending = pending[1:]
		for i, rule := range rules {
			size := len(rule[0])
			for l := 0; l+size <= len(source); l++ {
				window, cost := (1<<size-1)<<l, reached[s]+costs[i]
				fits := s.used&window == 0
				for j := range size {
					if rule[0][j] == '*' {
						cost++
					} else {
						fits = fits && rule[0][j] == s.text[l+j]
					}
				}
				if !fits {
					continue
				}
				next := state{s.text[:l] + rule[1] + s.text[l+size:], s.used | window}
				if known, found := reached[next]; !found || cost < known {
					reached[next] = cost
					pending = append(pending, next)
				}
			}
		}
	}
	best := -1
	for s, cost := range reached {
		if s.text == target && (best < 0 || cost < best) {
			best = cost
		}
	}
	return best
}

func TestRandom(t *testing.T) {
	r := newRandom()
	converted := 0
	for range 2500 {
		n := r.between(1, 6)
		source, target := r.text(n, "ab"), r.text(n, "ab")
		rules, costs := make([][]string, r.between(1, 6)), []int(nil)
		for i := range rules {
			size := r.between(1, min(4, n))
			pattern := []byte(r.text(size, "aabb*"))
			pattern[r.Intn(size)] = "ab"[r.Intn(2)]
			rules[i] = []string{string(pattern), r.text(size, "ab")}
			costs = append(costs, r.between(1, 9))
		}
		want := reference(source, target, rules, costs)
		if want > 0 {
			converted++
		}
		equal(t, minCost(source, target, rules, costs), want, source, target, rules, costs)
	}
	ok(t, converted > 500, converted)
}

func TestLarge(t *testing.T) {
	const n = 5000
	source, target := strings.Repeat("a", n), strings.Repeat("b", n)
	// Every rule matches everywhere, and only one-letter and full-length rules are needed.
	rules, costs := make([][]string, 200), make([]int, 200)
	for i := range rules {
		size := i%20 + 1
		stars := min(size-1, i/20%6)
		rules[i] = []string{strings.Repeat("*", stars) + strings.Repeat("a", size-stars), strings.Repeat("b", size)}
		costs[i] = 1000
	}
	equal(t, within(t, 150, func() int { return minCost(source, target, rules, costs) }), n/20*1000)
	// Patterns that fail on their last letter.
	for i := range rules {
		rules[i] = []string{strings.Repeat("a", 19) + "c", strings.Repeat("b", 20)}
	}
	equal(t, within(t, 150, func() int { return minCost(source, target, rules, costs) }), -1)
	equal(t, within(t, 150, func() int { return minCost(target, target, rules, costs) }), 0)
}
