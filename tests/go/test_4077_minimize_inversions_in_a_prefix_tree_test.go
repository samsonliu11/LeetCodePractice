package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minInversions([]string{"bad", "bag", "fig", "fed"}, []int{3, 1, 0, 2}), 2)
	equal(t, minInversions([]string{"ab", "ac", "ba", "bc"}, []int{0, 3, 1, 2}), 1)
	equal(t, minInversions([]string{"j"}, []int{0}), 0)
	// A prefix always precedes its extensions.
	equal(t, minInversions([]string{"a", "ab", "abc"}, []int{2, 1, 0}), 3)
}

// traversals lists every pre-order index sequence of the words that start with prefix.
func traversals(words []string, prefix string) [][]int {
	var own []int
	var children []string
	for i, word := range words {
		if len(word) < len(prefix) || word[:len(prefix)] != prefix {
			continue
		}
		if word == prefix {
			own = []int{i}
		} else if child := word[:len(prefix)+1]; !slices.Contains(children, child) {
			children = append(children, child)
		}
	}
	order := make([]int, len(children))
	for i := range order {
		order[i] = i
	}
	var result [][]int
	permute(order, func(order []int) {
		partial := [][]int{own}
		for _, c := range order {
			var longer [][]int
			for _, head := range partial {
				for _, tail := range traversals(words, children[c]) {
					longer = append(longer, slices.Concat(head, tail))
				}
			}
			partial = longer
		}
		result = append(result, partial...)
	})
	return result
}

func distinct(r random, n, longest int, alphabet string) []string {
	var words []string
	seen := map[string]bool{}
	for len(words) < n {
		if word := r.text(r.between(1, longest), alphabet); !seen[word] {
			seen[word] = true
			words = append(words, word)
		}
	}
	return words
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 6)
		words := distinct(r, n, r.between(2, 4), []string{"abc", "aj", "abcdefghij"}[r.Intn(3)])
		target := r.Perm(n)
		want := n * n
		for _, traversal := range traversals(words, "") {
			inversions := 0
			for b := range traversal {
				for a := range b {
					if slices.Index(target, traversal[a]) > slices.Index(target, traversal[b]) {
						inversions++
					}
				}
			}
			want = min(want, inversions)
		}
		equal(t, minInversions(words, target), want, words, target)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 10000
	// All four-letter words branch ten ways at every inner node.
	words := make([]string, n)
	for i := range words {
		words[i] = string([]byte{byte('a' + i/1000), byte('a' + i/100%10), byte('a' + i/10%10), byte('a' + i%10)})
	}
	sorted := make([]int, n)
	for i := range sorted {
		sorted[i] = i
	}
	equal(t, within(t, 600, func() int { return minInversions(words, sorted) }), 0)
	slices.Reverse(sorted)
	equal(t, within(t, 600, func() int { return minInversions(words, sorted) }), 0)
	within(t, 600, func() int { return minInversions(words, r.Perm(n)) })
	// Long shared prefixes keep large groups together to the last level.
	for i := range words {
		words[i] = "aaaaaaaaaaaaaaaa" + words[i]
	}
	within(t, 600, func() int { return minInversions(words, r.Perm(n)) })
	within(t, 600, func() int { return minInversions(distinct(r, n, 20, "ab"), r.Perm(n)) })
}
