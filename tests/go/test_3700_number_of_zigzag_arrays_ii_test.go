package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, zigZagArrays(3, 4, 5), 2)
	equal(t, zigZagArrays(3, 1, 3), 10)
}

func TestExhaustive(t *testing.T) {
	for size := 2; size <= 5; size++ {
		for n := 3; n <= 7; n++ {
			var count func(left, a, b int) int
			count = func(left, a, b int) int {
				if left == 0 {
					return 1
				}
				total := 0
				for c := 1; c <= size; c++ {
					if c != b && (b < c) != (a < b) {
						total += count(left-1, b, c)
					}
				}
				return total
			}
			want := 0
			for a := 1; a <= size; a++ {
				for b := 1; b <= size; b++ {
					if a != b {
						want += count(n-2, a, b)
					}
				}
			}
			equal(t, zigZagArrays(n, 1, size), want, n, size)
			equal(t, zigZagArrays(n, 70, 69+size), want, n, size)
		}
	}
}

func TestLinear(t *testing.T) {
	// Compare with a plain table over lengths, values and directions.
	const mod = 1000000007
	for _, size := range []int{4, 17, 40, 74, 75} {
		up, down := make([]int, size), make([]int, size)
		for x := range size {
			up[x], down[x] = x, size-1-x
		}
		for n := 3; n <= 400; n++ {
			nextUp, nextDown := make([]int, size), make([]int, size)
			total := 0
			for x := range size {
				for y := range size {
					if y < x {
						nextUp[x] += down[y]
					} else if y > x {
						nextDown[x] += up[y]
					}
				}
				nextUp[x] %= mod
				nextDown[x] %= mod
				total += nextUp[x] + nextDown[x]
			}
			up, down = nextUp, nextDown
			if n%57 == 0 || n < 5 || n == 400 {
				equal(t, zigZagArrays(n, 1, size), total%mod, n, size)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	const mod = 1000000007
	equal(t, zigZagArrays(1000000000, 1, 2), 2)
	// With three values the counts are twice the Fibonacci numbers F(n+2).
	a, b := 1, 0 // F(k+1), F(k)
	n := 1000000000
	for bit := 31; bit >= 0; bit-- {
		a, b = (a*a+b*b)%mod, b*(2*a-b+mod)%mod
		if (n+2)>>bit&1 == 1 {
			a, b = (a+b)%mod, a
		}
	}
	equal(t, zigZagArrays(n, 1, 3), 2*b%mod)
	within(t, 30, func() int { return zigZagArrays(n, 1, 75) })
}
