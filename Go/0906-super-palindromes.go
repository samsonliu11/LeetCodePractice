// Time: O(sqrt(sqrt(R)) * log R), where R = 10^18 bounds the range
// Space: O(1)
// Topic: Math, Enumeration, Palindrome

import "strconv"

func superpalindromesInRange(left string, right string) int {
	low, _ := strconv.Atoi(left)
	high, _ := strconv.Atoi(right)
	reversed := func(x int) int {
		mirror := 0
		for ; x > 0; x /= 10 {
			mirror = mirror*10 + x%10
		}
		return mirror
	}
	count := 0
	// Roots stay below 10^9, so halves of up to five digits generate all palindromic ones.
	for half := 1; half < 100000; half++ {
		tail, scale := reversed(half), 1
		for scale <= half {
			scale *= 10
		}
		even := half*scale + tail
		// The odd length shares the middle digit. Leading zeros of the mirror are kept in scale.
		odd := half*(scale/10) + tail%(scale/10)
		for _, root := range []int{odd, even} {
			if root < 1000000000 && low <= root*root && root*root <= high && reversed(root*root) == root*root {
				count++
			}
		}
	}
	return count
}
