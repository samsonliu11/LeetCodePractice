package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minStickers([]string{"with", "example", "science"}, "thehat"), 3)
	equal(t, minStickers([]string{"notice", "possible"}, "basicbasic"), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 800 {
		stickers := make([]string, r.between(1, 4))
		for i := range stickers {
			stickers[i] = r.text(r.between(1, 4), "abcd")
		}
		target := r.text(r.between(1, 6), "abcd")
		// Try every multiset of a growing number of stickers.
		var covers func(from, left int, letters string) bool
		covers = func(from, left int, letters string) bool {
			done := true
			for _, c := range "abcd" {
				done = done && strings.Count(letters, string(c)) >= strings.Count(target, string(c))
			}
			for i := from; i < len(stickers) && left > 0 && !done; i++ {
				done = covers(i, left-1, letters+stickers[i])
			}
			return done
		}
		want := -1
		for used := 1; used <= len(target) && want < 0; used++ {
			if covers(0, used, "") {
				want = used
			}
		}
		equal(t, minStickers(stickers, target), want, stickers, target)
	}
}

func TestLarge(t *testing.T) {
	alphabet := "abcdefghijklmno"
	stickers := make([]string, 50)
	for i := range stickers {
		stickers[i] = alphabet[i%15:i%15+1] + alphabet[i*7%15:i*7%15+1]
	}
	// Pairs i, 7i mod 15 form three cycles of four letters and three single letters.
	equal(t, within(t, 200, func() int { return minStickers(stickers, alphabet) }), 9)
	equal(t, minStickers([]string{"a"}, strings.Repeat("a", 15)), 15)
	equal(t, minStickers(stickers, "z"), -1)
}
