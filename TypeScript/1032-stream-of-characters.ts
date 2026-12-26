// Time: O(S) to build, O(1) per query
// Space: O(S) for S total word characters
// Topic: Design, Trie, Aho-Corasick
class StreamChecker {
  private readonly next: Int32Array;
  private readonly accepting: Uint8Array;
  private state = 0;

  constructor(words: string[]) {
    const capacity = words.reduce((total, word) => total + word.length, 1);
    this.next = new Int32Array(capacity * 26);
    this.accepting = new Uint8Array(capacity);
    let nodes = 1;
    for (const word of words) {
      let node = 0;
      for (let i = 0; i < word.length; i++) {
        const edge = node * 26 + word.charCodeAt(i) - 97;
        if (this.next[edge] === 0) this.next[edge] = nodes++;
        node = this.next[edge];
      }
      this.accepting[node] = 1;
    }

    const failure = new Int32Array(nodes);
    const queue = new Int32Array(nodes);
    let tail = 1;
    for (let head = 0; head < tail; head++) {
      const node = queue[head];
      const fallback = failure[node];
      // The suffix state is shallower, so its transitions and flag are already final.
      this.accepting[node] |= this.accepting[fallback];
      for (let letter = 0; letter < 26; letter++) {
        const child = this.next[node * 26 + letter];
        const jump = node === 0 ? 0 : this.next[fallback * 26 + letter];
        if (child === 0) {
          this.next[node * 26 + letter] = jump;
        } else {
          failure[child] = jump;
          queue[tail++] = child;
        }
      }
    }
  }

  query(letter: string): boolean {
    this.state = this.next[this.state * 26 + letter.charCodeAt(0) - 97];
    return this.accepting[this.state] === 1;
  }
}
