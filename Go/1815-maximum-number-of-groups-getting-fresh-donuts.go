// Time: O(s * b), where b is the batch size and s <= (2n/b + 1)^(b/2) the number of count states
// Space: O(s)
// Topic: Dynamic Programming, Bitmask, Greedy

func maxHappyGroups(batchSize int, groups []int) int {
	counts := make([]int, batchSize)
	for _, g := range groups {
		counts[g%batchSize]++
	}
	// Whole batches and complementary pairs are best served back to back.
	happy := counts[0]
	var sizes, limits, strides []int
	states := 1
	for low := 1; 2*low <= batchSize; low++ {
		high := batchSize - low
		pairs := min(counts[low], counts[high])
		if low == high {
			pairs = counts[low] / 2
		}
		happy += pairs
		size, left := low, counts[low]-pairs
		if low == high {
			left = counts[low] % 2
		} else if counts[high] > pairs {
			size, left = high, counts[high]-pairs
		}
		if left > 0 {
			sizes, limits, strides = append(sizes, size), append(limits, left), append(strides, states)
			states *= left + 1
		}
	}
	// A state encodes in mixed radix how many groups of each size were served; those counts
	// determine the leftover donuts.
	best := make([]int, states)
	for state := 1; state < states; state++ {
		served := 0
		for i, stride := range strides {
			used := state / stride % (limits[i] + 1)
			served += used * sizes[i]
			if used > 0 {
				best[state] = max(best[state], best[state-stride])
			}
		}
		// The last group leaves the state; the next one is happy if nothing is left over.
		if served%batchSize == 0 && state < states-1 {
			best[state]++
		}
	}
	if states > 1 {
		// The very first group is always happy.
		happy += best[states-1] + 1
	}
	return happy
}
