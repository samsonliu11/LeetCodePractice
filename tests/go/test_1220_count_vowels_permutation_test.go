package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countVowelPermutation(1), 5)
	equal(t, countVowelPermutation(2), 10)
	equal(t, countVowelPermutation(5), 68)
}

func TestExhaustive(t *testing.T) {
	follow := map[byte]string{'a': "e", 'e': "ai", 'i': "aeou", 'o': "iu", 'u': "a"}
	level := []byte("aeiou")
	for n := 1; n <= 12; n++ {
		equal(t, countVowelPermutation(n), len(level), n)
		var next []byte
		for _, c := range level {
			next = append(next, follow[c]...)
		}
		level = next
	}
}

func TestLarge(t *testing.T) {
	got := within(t, 20, func() int { return countVowelPermutation(20000) })
	ok(t, got >= 0 && got < 1_000_000_007)
	equal(t, countVowelPermutation(144), 18208803)
}
