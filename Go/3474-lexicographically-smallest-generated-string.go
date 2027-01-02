// Time: O(n * m)
// Space: O(n + m)
// Topic: Greedy, String

import (
	"bytes"
	"math/bits"
)

func generateString(str1 string, str2 string) string {
	n, m := len(str1), len(str2)
	word := make([]byte, n+m-1)
	for i := range n {
		if str1[i] == 'F' {
			continue
		}
		for j := range m {
			if word[i+j] != 0 && word[i+j] != str2[j] {
				return ""
			}
			word[i+j] = str2[j]
		}
	}
	// open[i] is the last position before i that no 'T' fixes, or -1.
	open := make([]int, n+m)
	open[0] = -1
	for i, c := range word {
		open[i+1] = open[i]
		if c == 0 {
			open[i+1] = i
			word[i] = 'a'
		}
	}
	// Each 'F' window is decided at its last open position, when all its other letters are known.
	// Windows sharing that position can rule out at most two letters, so a choice always exists.
	pattern := []byte(str2)
	banned := uint32(0)
	for i := range n {
		p := open[i+m]
		if i > 0 && p != open[i+m-1] {
			banned = 0
		}
		if str1[i] == 'T' {
			continue
		}
		if p < i {
			if bytes.Equal(word[i:i+m], pattern) {
				return ""
			}
			continue
		}
		if bytes.Equal(word[i:p], pattern[:p-i]) && bytes.Equal(word[p+1:i+m], pattern[p-i+1:]) {
			banned |= 1 << (pattern[p-i] - 'a')
			word[p] = 'a' + byte(bits.TrailingZeros32(^banned))
		}
	}
	return string(word)
}
