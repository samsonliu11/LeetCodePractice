// Time: O(n)
// Space: O(min(n, indexDiff))
// Topic: Bucket Sort, Sliding Window, Hash Table

func containsNearbyAlmostDuplicate(nums []int, indexDiff int, valueDiff int) bool {
	const offset = 1_000_000_000
	// Numbers in the same bucket are close enough, so each bucket holds at most one.
	width := valueDiff + 1
	buckets := make(map[int]int)
	for i, x := range nums {
		if i > indexDiff {
			delete(buckets, (nums[i-indexDiff-1]+offset)/width)
		}
		bucket := (x + offset) / width
		if _, found := buckets[bucket]; found {
			return true
		}
		if y, found := buckets[bucket-1]; found && x-y <= valueDiff {
			return true
		}
		if y, found := buckets[bucket+1]; found && y-x <= valueDiff {
			return true
		}
		buckets[bucket] = x
	}
	return false
}
