package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, fullJustify([]string{"This", "is", "an", "example", "of", "text", "justification."}, 16), []string{"This    is    an", "example  of text", "justification.  "})
	equal(t, fullJustify([]string{"What", "must", "be", "acknowledgment", "shall", "be"}, 16), []string{"What   must   be", "acknowledgment  ", "shall be        "})
	equal(t, fullJustify([]string{"Science", "is", "what", "we", "understand", "well", "enough", "to", "explain", "to", "a", "computer.", "Art", "is", "everything", "else", "we", "do"}, 20), []string{"Science  is  what we", "understand      well", "enough to explain to", "a  computer.  Art is", "everything  else  we", "do                  "})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		width := r.between(1, 25)
		words := make([]string, r.between(1, 12))
		for i := range words {
			words[i] = r.text(r.between(1, min(width, 9)), "abc.")
		}
		lines := fullJustify(words, width)
		equal(t, strings.Fields(strings.Join(lines, " ")), words, width)
		at := 0
		for i, text := range lines {
			equal(t, len(text), width, text)
			count := len(strings.Fields(text))
			ok(t, count > 0, words, width)
			at += count
			if i == len(lines)-1 {
				equal(t, strings.TrimRight(text, " "), strings.Join(words[at-count:], " "))
				continue
			}
			// The next word must not fit any more.
			ok(t, len(strings.Join(words[at-count:at+1], " ")) > width, words, width, lines)
			if count == 1 {
				equal(t, strings.TrimRight(text, " "), words[at-1])
				continue
			}
			ok(t, text[0] != ' ' && text[width-1] != ' ', text)
			gaps := strings.FieldsFunc(text, func(c rune) bool { return c != ' ' })
			for j := 1; j < len(gaps); j++ {
				ok(t, len(gaps[j]) <= len(gaps[j-1]) && len(gaps[j]) >= len(gaps[0])-1, text)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	words := make([]string, 300)
	for i := range words {
		words[i] = "a"
	}
	lines := within(t, 20, func() []string { return fullJustify(words, 100) })
	equal(t, len(lines), 6)
	equal(t, lines[0], "a "+strings.Repeat(" a", 49))
	equal(t, len(fullJustify(words, 1)), 300)
}
