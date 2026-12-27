// Shared helpers for Go solution tests.
package solution

import (
	"cmp"
	"fmt"
	"math"
	"math/rand"
	"reflect"
	"slices"
	"syscall"
	"testing"
	"time"
)

const seed = 20261227

func clip(value any) string {
	text := fmt.Sprintf("%v", value)
	if len(text) > 2000 {
		return text[:2000] + "..."
	}
	return text
}

// equal treats nil and empty slices as the same value, as the judge does.
func equal[T any](t *testing.T, actual, expected T, context ...any) {
	t.Helper()
	a, e := reflect.ValueOf(&actual).Elem(), reflect.ValueOf(&expected).Elem()
	if a.Kind() == reflect.Slice && a.Len() == 0 && e.Len() == 0 {
		return
	}
	if !reflect.DeepEqual(actual, expected) {
		t.Fatalf("got %s, want %s, input %s", clip(actual), clip(expected), clip(context))
	}
}

func ok(t *testing.T, condition bool, context ...any) {
	t.Helper()
	if !condition {
		t.Fatalf("condition does not hold: %s", clip(context))
	}
}

func near(t *testing.T, actual, expected, tolerance float64, context ...any) {
	t.Helper()
	if !(math.Abs(actual-expected) <= tolerance) {
		t.Fatalf("got %v, want %v, input %s", actual, expected, clip(context))
	}
}

func sorted[T cmp.Ordered](items []T) []T {
	result := slices.Clone(items)
	slices.Sort(result)
	return result
}

func clone2[T any](rows [][]T) [][]T {
	result := make([][]T, len(rows))
	for i, row := range rows {
		result[i] = slices.Clone(row)
	}
	return result
}

func cpuTime() time.Duration {
	var usage syscall.Rusage
	if err := syscall.Getrusage(syscall.RUSAGE_SELF, &usage); err != nil {
		panic(err)
	}
	return time.Duration(usage.Utime.Nano() + usage.Stime.Nano())
}

// within budgets process CPU time, so parallel validation jobs do not inflate the measurement.
func within[T any](t *testing.T, milliseconds int, run func() T) T {
	t.Helper()
	start := cpuTime()
	value := run()
	if elapsed := cpuTime() - start; elapsed > time.Duration(milliseconds)*time.Millisecond {
		t.Fatalf("took %v of CPU time, budget %d ms", elapsed, milliseconds)
	}
	return value
}

type random struct{ *rand.Rand }

func newRandom() random { return random{rand.New(rand.NewSource(seed))} }

// between returns a uniform integer in [low, high].
func (r random) between(low, high int) int { return low + r.Intn(high-low+1) }

func (r random) pick(options ...int) int { return options[r.Intn(len(options))] }

func (r random) ints(n, low, high int) []int {
	result := make([]int, n)
	for i := range result {
		result[i] = r.between(low, high)
	}
	return result
}

func (r random) grid(rows, cols, low, high int) [][]int {
	result := make([][]int, rows)
	for i := range result {
		result[i] = r.ints(cols, low, high)
	}
	return result
}

func (r random) text(n int, alphabet string) string {
	result := make([]byte, n)
	for i := range result {
		result[i] = alphabet[r.Intn(len(alphabet))]
	}
	return string(result)
}

// tree returns the edges of a random labelled tree on vertices 0..n-1.
func (r random) tree(n int) [][]int {
	label := r.Perm(n)
	edges := make([][]int, 0, n)
	for v := 1; v < n; v++ {
		edge := []int{label[r.Intn(v)], label[v]}
		if r.Intn(2) == 0 {
			edge[0], edge[1] = edge[1], edge[0]
		}
		edges = append(edges, edge)
	}
	return edges
}

// line returns the edges of the path 0-1-...-(n-1), and star those of a hub at 0.
func line(n int) [][]int {
	edges := make([][]int, n-1)
	for i := range edges {
		edges[i] = []int{i, i + 1}
	}
	return edges
}

func star(n int) [][]int {
	edges := make([][]int, n-1)
	for i := range edges {
		edges[i] = []int{0, i + 1}
	}
	return edges
}

// shift adds offset to every entry.
func shift(rows [][]int, offset int) [][]int {
	result := clone2(rows)
	for _, row := range result {
		for i := range row {
			row[i] += offset
		}
	}
	return result
}

// distances returns all pairwise edge counts of a graph on vertices 0..n-1.
func distances(n int, edges [][]int) [][]int {
	result := make([][]int, n)
	for a := range result {
		result[a] = make([]int, n)
		for b := range result[a] {
			if a != b {
				result[a][b] = n * n
			}
		}
	}
	for _, e := range edges {
		result[e[0]][e[1]], result[e[1]][e[0]] = 1, 1
	}
	for k := range result {
		for a := range result {
			for b := range result {
				result[a][b] = min(result[a][b], result[a][k]+result[k][b])
			}
		}
	}
	return result
}

// permute visits every ordering of items in place.
func permute(items []int, visit func([]int)) {
	var place func(k int)
	place = func(k int) {
		if k == len(items) {
			visit(items)
			return
		}
		for i := k; i < len(items); i++ {
			items[k], items[i] = items[i], items[k]
			place(k + 1)
			items[k], items[i] = items[i], items[k]
		}
	}
	place(0)
}
