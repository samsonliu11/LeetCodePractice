package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, scoreOfStudents("7+3*1*2", []int{20, 13, 42}), 7)
	equal(t, scoreOfStudents("3+5*2", []int{13, 0, 10, 13, 13, 16, 16}), 19)
	equal(t, scoreOfStudents("6+0*1", []int{12, 9, 6, 4, 8, 6}), 10)
}

// evaluate returns the values of every order of operations, and the conventional one.
func evaluate(s string) (map[int]bool, int) {
	if len(s) == 1 {
		value := int(s[0] - '0')
		return map[int]bool{value: true}, value
	}
	all := map[int]bool{}
	for i := 1; i < len(s); i += 2 {
		left, _ := evaluate(s[:i])
		right, _ := evaluate(s[i+1:])
		for a := range left {
			for b := range right {
				if s[i] == '+' {
					all[a+b] = true
				} else {
					all[a*b] = true
				}
			}
		}
	}
	correct := 0
	for _, term := range strings.Split(s, "+") {
		product := 1
		for _, factor := range strings.Split(term, "*") {
			product *= int(factor[0] - '0')
		}
		correct += product
	}
	return all, correct
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 400 {
		s := r.text(1, "0123456789")
		for range r.between(1, 5) {
			s += r.text(1, "+*") + r.text(1, "0123456789")
		}
		all, correct := evaluate(s)
		if correct > 1000 {
			continue
		}
		answers := append(r.ints(20, 0, 1000), 0, correct)
		for value := range all {
			if value <= 1000 {
				answers = append(answers, value)
			}
		}
		want := 0
		for _, answer := range answers {
			if answer == correct {
				want += 5
			} else if all[answer] {
				want += 2
			}
		}
		equal(t, scoreOfStudents(s, answers), want, s, answers)
	}
}

func TestLarge(t *testing.T) {
	answers := make([]int, 10000)
	for i := range answers {
		answers[i] = 16
	}
	ones := strings.Repeat("1+", 15) + "1"
	equal(t, within(t, 400, func() int { return scoreOfStudents(ones, answers) }), 50000)
	mixed := strings.Repeat("1+2*", 7) + "1+3"
	within(t, 400, func() int { return scoreOfStudents(mixed, answers) })
	// Only the sum of two large products times zero gives 0.
	equal(t, scoreOfStudents("9*9*9+9*9*9*0", []int{0, 729}), 7)
}
