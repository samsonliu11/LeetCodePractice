// Time: O(n^2)
// Space: O(1)
// Topic: Greedy, Two Pointers, String

func longestDecomposition(text string) int {
	parts := 0
	// Cutting the shortest matching ends never loses, because a longer match contains them twice.
	for size := 1; 2*size <= len(text); size++ {
		if text[:size] == text[len(text)-size:] {
			text = text[size : len(text)-size]
			parts += 2
			size = 0
		}
	}
	if text != "" {
		parts++
	}
	return parts
}
