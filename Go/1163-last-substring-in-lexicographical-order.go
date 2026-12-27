// Time: O(n)
// Space: O(1)
// Topic: Two Pointers, String

func lastSubstring(s string) string {
	// The answer is a suffix. best and rival are candidates that agree on their first same letters.
	best, rival, same := 0, 1, 0
	for rival+same < len(s) {
		switch a, b := s[best+same], s[rival+same]; {
		case a == b:
			same++
		case a < b:
			// Every start in best..best+same loses to its counterpart after rival.
			best, rival = rival, max(rival, best+same)+1
			same = 0
		default:
			rival += same + 1
			same = 0
		}
	}
	return s[best:]
}
