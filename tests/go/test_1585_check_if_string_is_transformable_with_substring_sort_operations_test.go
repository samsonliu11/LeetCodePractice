package solution

import (
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, isTransformable("84532", "34852"), true)
	equal(t, isTransformable("34521", "23415"), true)
	equal(t, isTransformable("12345", "12435"), false)
}

func TestExhaustive(t *testing.T) {
	r := newRandom()
	for round := 0; round < 150; round++ {
		s := r.text(r.between(1, 6), "01239")
		reachable, queue := map[string]bool{s: true}, []string{s}
		for len(queue) > 0 {
			a := queue[0]
			queue = queue[1:]
			for i := range a {
				for j := i + 2; j <= len(a); j++ {
					b := []byte(a)
					slices.Sort(b[i:j])
					if !reachable[string(b)] {
						reachable[string(b)] = true
						queue = append(queue, string(b))
					}
				}
			}
		}
		letters := make([]int, len(s))
		for i := range letters {
			letters[i] = int(s[i])
		}
		permute(letters, func(p []int) {
			b := make([]byte, len(p))
			for i, x := range p {
				b[i] = byte(x)
			}
			equal(t, isTransformable(s, string(b)), reachable[string(b)], s, string(b))
		})
		equal(t, isTransformable(s, strings.Repeat("7", len(s))), false)
	}
}

func TestLarge(t *testing.T) {
	down := strings.Repeat("9", 50000) + strings.Repeat("0", 50000)
	up := strings.Repeat("0", 50000) + strings.Repeat("9", 50000)
	equal(t, within(t, 100, func() bool { return isTransformable(down, up) }), true)
	equal(t, isTransformable(up, down), false)
}
