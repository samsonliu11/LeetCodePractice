// Time: O(1) average per operation
// Space: O(n + c), c = largest count
// Topic: Design, Hash Table, Counting Sort

type AllOne struct {
	entries map[string]*entry
	// ranked lists the entries by falling count; above[c] of them have a count larger than c.
	ranked []*entry
	above  []int
}

type entry struct {
	key       string
	count, at int
}

func Constructor() AllOne {
	return AllOne{entries: map[string]*entry{}, above: []int{0}}
}

func (this *AllOne) move(e *entry, to int) {
	other := this.ranked[to]
	this.ranked[e.at], this.ranked[to] = other, e
	other.at, e.at = e.at, to
}

func (this *AllOne) Inc(key string) {
	e := this.entries[key]
	if e == nil {
		e = &entry{key: key, at: len(this.ranked)}
		this.entries[key] = e
		this.ranked = append(this.ranked, e)
	}
	// The first entry of a count can grow without breaking the order.
	this.move(e, this.above[e.count])
	this.above[e.count]++
	if e.count++; e.count == len(this.above) {
		this.above = append(this.above, 0)
	}
}

func (this *AllOne) Dec(key string) {
	e := this.entries[key]
	e.count--
	this.above[e.count]--
	this.move(e, this.above[e.count])
	if e.count == 0 {
		last := len(this.ranked) - 1
		this.ranked[last] = nil
		this.ranked = this.ranked[:last]
		delete(this.entries, key)
	}
}

func (this *AllOne) GetMaxKey() string {
	if len(this.ranked) == 0 {
		return ""
	}
	return this.ranked[0].key
}

func (this *AllOne) GetMinKey() string {
	if len(this.ranked) == 0 {
		return ""
	}
	return this.ranked[len(this.ranked)-1].key
}
