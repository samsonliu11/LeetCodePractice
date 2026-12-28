package solution

import (
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minMovesToMakePalindrome("aabb"), 2)
	equal(t, minMovesToMakePalindrome("letelt"), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 400 {
		half := r.text(r.between(1, 3), "abc")
		letters := []byte(half + half)
		if r.Intn(2) == 0 {
			letters = append(letters, r.text(1, "abc")...)
		}
		r.Shuffle(len(letters), func(i, j int) { letters[i], letters[j] = letters[j], letters[i] })
		s := string(letters)
		seen, queue := map[string]int{s: 0}, []string{s}
		for head := 0; ; head++ {
			at := queue[head]
			b := []byte(at)
			slices.Reverse(b)
			if string(b) == at {
				equal(t, minMovesToMakePalindrome(s), seen[at], s)
				break
			}
			for i := 1; i < len(at); i++ {
				next := []byte(at)
				next[i], next[i-1] = next[i-1], next[i]
				if _, found := seen[string(next)]; !found {
					seen[string(next)] = seen[at] + 1
					queue = append(queue, string(next))
				}
			}
		}
	}
}

func TestLarge(t *testing.T) {
	a, b := strings.Repeat("a", 1000), strings.Repeat("b", 1000)
	equal(t, within(t, 20, func() int { return minMovesToMakePalindrome(a + b) }), 500000)
	equal(t, minMovesToMakePalindrome(a), 0)
	equal(t, minMovesToMakePalindrome("z"+a), 500)
}
