package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximizeXorAndXor([]int{2, 3}), int64(5))
	equal(t, maximizeXorAndXor([]int{1, 3, 2}), int64(6))
	equal(t, maximizeXorAndXor([]int{2, 3, 6, 7}), int64(15))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 700 {
		nums := r.ints(r.between(1, 7), 1, r.pick(3, 15, 100, 1000000000))
		want := 0
		var place func(i, a, b, c int, used bool)
		place = func(i, a, b, c int, used bool) {
			if i == len(nums) {
				if !used {
					b = 0
				}
				want = max(want, a+b+c)
				return
			}
			place(i+1, a^nums[i], b, c, used)
			place(i+1, a, b&nums[i], c, true)
			place(i+1, a, b, c^nums[i], used)
		}
		place(0, 0, 1<<30-1, 0, false)
		equal(t, maximizeXorAndXor(nums), int64(want), nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := r.ints(19, 1, 1000000000)
	within(t, 1000, func() int64 { return maximizeXorAndXor(nums) })
	for i := range nums {
		nums[i] = 1 << i
	}
	// Everything in A alone reaches all bits; AND only repeats what the XORs lose.
	equal(t, within(t, 1000, func() int64 { return maximizeXorAndXor(nums) }), int64(1<<19-1))
	for i := range nums {
		nums[i] = 1000000000
	}
	equal(t, within(t, 1000, func() int64 { return maximizeXorAndXor(nums) }), int64(3000000000))
}
