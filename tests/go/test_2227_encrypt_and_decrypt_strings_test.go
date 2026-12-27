package solution

import "testing"

func TestExample(t *testing.T) {
	target := Constructor([]byte{'a', 'b', 'c', 'd'}, []string{"ei", "zf", "ei", "am"}, []string{"abcd", "acbd", "adbc", "badc", "dacb", "cadb", "cbda", "abad"})
	equal(t, target.Encrypt("abcd"), "eizfeiam")
	equal(t, target.Decrypt("eizfeiam"), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	hits := 0
	for round := 0; round < 1000; round++ {
		size := r.between(1, 5)
		keys, values := []byte("abcde")[:size], make([]string, size)
		for i := range values {
			values[i] = r.text(2, "xy")
		}
		known := map[string]bool{}
		for range 20 {
			known[r.text(r.between(1, 4), "abcde")] = true
		}
		var dictionary []string
		for word := range known {
			dictionary = append(dictionary, word)
		}
		target := Constructor(keys, values, dictionary)
		for range 10 {
			word, want := r.text(r.between(1, 4), string(keys)), ""
			for _, c := range word {
				want += values[c-'a']
			}
			equal(t, target.Encrypt(word), want)
			var expand func(rest, plain string) int
			expand = func(rest, plain string) int {
				if rest == "" {
					if known[plain] {
						return 1
					}
					return 0
				}
				total := 0
				for i, value := range values {
					if value == rest[:2] {
						total += expand(rest[2:], plain+string(keys[i]))
					}
				}
				return total
			}
			count := expand(want, "")
			hits += count
			equal(t, target.Decrypt(want), count, values, dictionary, want)
		}
	}
	ok(t, hits > 1000, hits)
}

func TestMissing(t *testing.T) {
	target := Constructor([]byte("a"), []string{"zz"}, []string{"ab", "a"})
	equal(t, target.Encrypt("ab"), "")
	equal(t, target.Decrypt("zz"), 1)
	equal(t, target.Decrypt("zzzz"), 0)
}
