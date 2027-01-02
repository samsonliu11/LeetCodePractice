// Time: O(n + T log T * α(n)), where T is the threshold
// Space: O(n + T)
// Topic: Union-Find, Number Theory, Graph

func countComponents(nums []int, threshold int) int {
	parent := make([]int32, len(nums))
	for i := range parent {
		parent[i] = int32(i)
	}
	find := func(v int32) int32 {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}
	// lcm(a, b) <= threshold exactly when a and b divide a common m <= threshold.
	divisor := make([]int32, threshold+1)
	components := len(nums)
	for i, x := range nums {
		for m := x; m <= threshold; m += x {
			if divisor[m] == 0 {
				divisor[m] = int32(i + 1)
				continue
			}
			if a, b := find(int32(i)), find(divisor[m]-1); a != b {
				parent[a] = b
				components--
			}
		}
	}
	return components
}
