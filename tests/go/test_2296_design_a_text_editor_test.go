package solution

import (
	"strings"
	"testing"
)

func TestExample(t *testing.T) {
	target := Constructor()
	target.AddText("leetcode")
	equal(t, target.DeleteText(4), 4)
	target.AddText("practice")
	equal(t, target.CursorRight(3), "etpractice")
	equal(t, target.CursorLeft(8), "leet")
	equal(t, target.DeleteText(10), 4)
	equal(t, target.CursorLeft(2), "")
	equal(t, target.CursorRight(6), "practi")
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 300; round++ {
		target := Constructor()
		text, cursor := "", 0
		for range 60 {
			k := r.between(1, r.pick(3, 40))
			switch r.Intn(4) {
			case 0:
				added := r.text(k, "abcdefghijklmnopqrstuvwxyz")
				target.AddText(added)
				text = text[:cursor] + added + text[cursor:]
				cursor += k
			case 1:
				count := min(k, cursor)
				equal(t, target.DeleteText(k), count)
				text = text[:cursor-count] + text[cursor:]
				cursor -= count
			case 2:
				cursor = max(0, cursor-k)
				equal(t, target.CursorLeft(k), text[max(0, cursor-10):cursor])
			default:
				cursor = min(len(text), cursor+k)
				equal(t, target.CursorRight(k), text[max(0, cursor-10):cursor])
			}
		}
	}
}

func TestLarge(t *testing.T) {
	target := Constructor()
	chunk := strings.Repeat("x", 40)
	within(t, 100, func() int {
		for i := range 20000 {
			if i%2 == 0 {
				target.AddText(chunk)
			} else {
				target.CursorLeft(39)
			}
		}
		return target.DeleteText(40)
	})
	equal(t, target.CursorLeft(1), "xxxxxxxxxx")
}
