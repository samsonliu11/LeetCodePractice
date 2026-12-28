package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, kSimilarity("ab", "ba"), 1)
	equal(t, kSimilarity("abc", "bca"), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 400 {
		s := []byte(r.text(r.between(1, 7), "abcdef"[:r.between(2, 6)]))
		a := string(s)
		r.Shuffle(len(s), func(i, j int) { s[i], s[j] = s[j], s[i] })
		b := string(s)
		seen, queue := map[string]int{a: 0}, []string{a}
		for head := 0; ; head++ {
			at := queue[head]
			if at == b {
				equal(t, kSimilarity(a, b), seen[at], a, b)
				break
			}
			for i := range at {
				for j := range i {
					next := []byte(at)
					next[i], next[j] = next[j], next[i]
					if _, found := seen[string(next)]; !found {
						seen[string(next)] = seen[at] + 1
						queue = append(queue, string(next))
					}
				}
			}
		}
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	within(t, 2000, func() int {
		for range 200 {
			s := []byte("abcdefabcdefabcdefab")
			r.Shuffle(20, func(i, j int) { s[i], s[j] = s[j], s[i] })
			a := string(s)
			r.Shuffle(20, func(i, j int) { s[i], s[j] = s[j], s[i] })
			ok(t, kSimilarity(a, string(s)) <= 17, a, string(s))
		}
		return 0
	})
	equal(t, kSimilarity("abcdef", "bcdefa"), 5)
	equal(t, kSimilarity("aaaaaaaaaabbbbbbbbbb", "bbbbbbbbbbaaaaaaaaaa"), 10)
	equal(t, kSimilarity("a", "a"), 0)
}
