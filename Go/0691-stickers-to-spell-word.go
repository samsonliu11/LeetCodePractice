// Time: O(n * 2^m * k), m = target.length, k = distinct letters in the target
// Space: O(2^m + nk)
// Topic: String, Breadth-First Search, Bitmask

import "math/bits"

func minStickers(stickers []string, target string) int {
	full := 1<<len(target) - 1
	var places [26]int
	for i := range len(target) {
		places[target[i]-'a'] |= 1 << i
	}
	counts := make([][26]int8, len(stickers))
	for i, sticker := range stickers {
		for j := range len(sticker) {
			counts[i][sticker[j]-'a']++
		}
	}
	seen := make([]bool, full+1)
	level := []int{full}
	for used := 1; len(level) > 0; used++ {
		var next []int
		for _, missing := range level {
			// Some sticker has to supply the first missing letter, so it may as well be the next.
			first := target[bits.TrailingZeros(uint(missing))] - 'a'
			for i := range counts {
				if counts[i][first] == 0 {
					continue
				}
				left := missing
				for c, count := range counts[i] {
					// Equal letters always leave in the same order, which merges equal multisets.
					for places[c]&left > 0 && count > 0 {
						left &^= places[c] & left & -(places[c] & left)
						count--
					}
				}
				if left == 0 {
					return used
				}
				if !seen[left] {
					seen[left] = true
					next = append(next, left)
				}
			}
		}
		level = next
	}
	return -1
}
