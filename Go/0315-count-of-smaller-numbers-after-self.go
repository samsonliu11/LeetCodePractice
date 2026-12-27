// Time: O(n log V), where V is the value range
// Space: O(V)
// Topic: Binary Indexed Tree, Array

func countSmaller(nums []int) []int {
	const offset = 10001
	tree := make([]int, 2*offset)
	counts := make([]int, len(nums))
	for i := len(nums) - 1; i >= 0; i-- {
		rank := nums[i] + offset
		for j := rank - 1; j > 0; j &= j - 1 {
			counts[i] += tree[j]
		}
		for j := rank; j < len(tree); j += j & -j {
			tree[j]++
		}
	}
	return counts
}
