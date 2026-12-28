// Time: O(n)
// Space: O(1)
// Topic: String, Sliding Window, Rolling Hash

func subStrHash(s string, power int, modulo int, k int, hashValue int) string {
	value := func(i int) int { return int(s[i]-'a') + 1 }
	// Scanning backwards turns the removal of a letter into a subtraction instead of a division.
	hash, leaving, found := 0, 1, 0
	for i := len(s) - 1; i >= 0; i-- {
		hash = (hash*power + value(i)) % modulo
		if i+k < len(s) {
			hash = (hash + modulo - value(i+k)*leaving%modulo) % modulo
		} else {
			leaving = leaving * power % modulo
		}
		if i+k <= len(s) && hash == hashValue {
			found = i
		}
	}
	return s[found : found+k]
}
