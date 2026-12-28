// Time: O(k * c), c = total number of coins
// Space: O(k)
// Topic: Array, Dynamic Programming, Prefix Sum

func maxValueOfCoins(piles [][]int, k int) int {
	best := make([]int, k+1)
	available := 0
	for _, pile := range piles {
		available += len(pile)
		// Going down keeps best[taken-i] free of coins from this pile.
		for taken := min(k, available); taken > 0; taken-- {
			sum := 0
			for i, coin := range pile[:min(len(pile), taken)] {
				sum += coin
				best[taken] = max(best[taken], best[taken-i-1]+sum)
			}
		}
	}
	return best[k]
}
