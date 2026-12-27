// Time: O(k) per call, O(|text|) for AddText
// Space: O(n)
// Topic: Design, Stack, String

type TextEditor struct {
	// after stores the text right of the cursor in reverse order.
	before, after []byte
}

func Constructor() TextEditor {
	return TextEditor{}
}

func (this *TextEditor) AddText(text string) {
	this.before = append(this.before, text...)
}

func (this *TextEditor) DeleteText(k int) int {
	count := min(k, len(this.before))
	this.before = this.before[:len(this.before)-count]
	return count
}

func (this *TextEditor) CursorLeft(k int) string {
	move(&this.before, &this.after, k)
	return this.tail()
}

func (this *TextEditor) CursorRight(k int) string {
	move(&this.after, &this.before, k)
	return this.tail()
}

func (this *TextEditor) tail() string {
	return string(this.before[max(0, len(this.before)-10):])
}

func move(from, to *[]byte, k int) {
	for range min(k, len(*from)) {
		last := len(*from) - 1
		*to = append(*to, (*from)[last])
		*from = (*from)[:last]
	}
}
