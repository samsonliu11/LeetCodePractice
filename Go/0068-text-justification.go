// Time: O(c + n * w), c = total length of words, w = maxWidth
// Space: O(n * w)
// Topic: String, Greedy, Simulation

func fullJustify(words []string, maxWidth int) []string {
	var lines []string
	line := make([]byte, 0, maxWidth)
	pad := func(count int) {
		for range count {
			line = append(line, ' ')
		}
	}
	for first := 0; first < len(words); {
		next, letters := first, 0
		for next < len(words) && letters+len(words[next])+next-first <= maxWidth {
			letters += len(words[next])
			next++
		}
		gaps, spaces := next-first-1, maxWidth-letters
		line = append(line[:0], words[first]...)
		for i, word := range words[first+1 : next] {
			if next == len(words) {
				pad(1)
			} else if i < spaces%gaps {
				pad(spaces/gaps + 1)
			} else {
				pad(spaces / gaps)
			}
			line = append(line, word...)
		}
		pad(maxWidth - len(line))
		lines = append(lines, string(line))
		first = next
	}
	return lines
}
