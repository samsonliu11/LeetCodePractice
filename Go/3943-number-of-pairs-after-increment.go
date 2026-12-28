// Time: O((n + q) * b + q * m * n / b) expected, b = 256, m = nums1.length
// Space: O(n + q)
// Topic: Array, Hash Table, Square Root Decomposition, Offline Queries

func numberOfPairs(nums1 []int, nums2 []int, queries [][]int) []int {
	const block, slotBits = 256, 10
	const slots = 1 << slotBits
	totals := 0
	for _, q := range queries {
		if q[0] == 2 {
			totals++
		}
	}
	answer := make([]int, totals)

	// Blocks are independent, so each one replays all queries with a table that stays in cache.
	var keys [slots]int
	var counts [slots]int
	find := func(value int) int {
		slot := int(uint64(value) * 0x9E3779B97F4A7C15 >> (64 - slotBits))
		for counts[slot] > 0 && keys[slot] != value {
			slot = (slot + 1) % slots
		}
		return slot
	}
	var buffer [block]int
	for start := 0; start < len(nums2); start += block {
		values := buffer[:copy(buffer[:], nums2[start:])]
		rebuild := func() {
			clear(counts[:])
			for _, value := range values {
				slot := find(value)
				keys[slot] = value
				counts[slot]++
			}
		}
		rebuild()
		raised, asked := 0, 0
		for _, q := range queries {
			if q[0] == 2 {
				for _, x := range nums1 {
					answer[asked] += counts[find(q[1]-raised-x)]
				}
				asked++
				continue
			}
			low, high := max(q[1]-start, 0), min(q[2]-start+1, len(values))
			if low >= high {
				continue
			}
			if high-low == len(values) {
				raised += q[3]
				continue
			}
			for i := low; i < high; i++ {
				values[i] += q[3]
			}
			rebuild()
		}
	}
	return answer
}
