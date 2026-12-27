// Time: O(log(min(targetX, targetY)))
// Space: O(1)
// Topic: Math, Number Theory

func isReachable(targetX int, targetY int) bool {
	// Subtraction keeps the greatest common divisor and doubling can only double it.
	for targetY > 0 {
		targetX, targetY = targetY, targetX%targetY
	}
	return targetX&(targetX-1) == 0
}
