package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minPartitionScore([]int{5, 1, 2, 1}, 2), int64(25))
	equal(t, minPartitionScore([]int{1, 2, 3, 4}, 1), int64(55))
	equal(t, minPartitionScore([]int{1, 1, 1}, 3), int64(3))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 10)
		nums := r.ints(n, 1, r.pick(3, 10, 10000))
		want := make([]int, n+1)
		for mask := range 1 << (n - 1) {
			parts, score, sum := 1, 0, 0
			for i, x := range nums {
				sum += x
				if i == n-1 || mask>>i&1 == 1 {
					score += sum * (sum + 1) / 2
					sum = 0
					if i < n-1 {
						parts++
					}
				}
			}
			if want[parts] == 0 || score < want[parts] {
				want[parts] = score
			}
		}
		for k := 1; k <= n; k++ {
			equal(t, minPartitionScore(nums, k), int64(want[k]), nums, k)
		}
	}
}

func TestLarge(t *testing.T) {
	nums := newRandom().ints(1000, 10000, 10000)
	equal(t, minPartitionScore(nums, 1), int64(10000000*10000001/2))
	equal(t, within(t, 500, func() int64 { return minPartitionScore(nums, 1000) }), int64(1000*10000*10001/2))
	equal(t, within(t, 500, func() int64 { return minPartitionScore(nums, 500) }), int64(500*20000*20001/2))
}
