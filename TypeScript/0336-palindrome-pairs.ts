// Time: O(S) for S total characters, plus the output
// Space: O(S)
// Topic: String, Trie, KMP
function palindromePairs(words: string[]): number[][] {
  const reversed = words.map((word) => [...word].reverse().join(""));
  const capacity = words.reduce((total, word) => total + word.length, 1);

  // Reports every key that is a prefix of a probe whose remaining characters form a palindrome.
  type Report = (key: number, probe: number, rest: number) => void;
  const match = (keys: string[], probes: string[], mirrors: string[], report: Report): void => {
    const firstChild = new Int32Array(capacity);
    const sibling = new Int32Array(capacity);
    const label = new Uint8Array(capacity);
    const keyAt = new Int32Array(capacity).fill(-1);
    let nodes = 1;
    const step = (node: number, letter: number): number => {
      let child = firstChild[node];
      while (child !== 0 && label[child] !== letter) child = sibling[child];
      return child;
    };
    keys.forEach((key, index) => {
      let node = 0;
      for (let i = 0; i < key.length; i++) {
        const letter = key.charCodeAt(i);
        let child = step(node, letter);
        if (child === 0) {
          child = nodes++;
          label[child] = letter;
          sibling[child] = firstChild[node];
          firstChild[node] = child;
        }
        node = child;
      }
      keyAt[node] = index;
    });

    probes.forEach((probe, index) => {
      // Borders of mirror + "#" + probe are exactly the palindromic suffixes of the probe.
      const text = `${mirrors[index]}#${probe}`;
      const border = new Int32Array(text.length);
      for (let i = 1; i < text.length; i++) {
        let length = border[i - 1];
        while (length > 0 && text.charCodeAt(i) !== text.charCodeAt(length)) length = border[length - 1];
        border[i] = text.charCodeAt(i) === text.charCodeAt(length) ? length + 1 : 0;
      }
      const palindrome = new Uint8Array(probe.length + 1);
      palindrome[0] = 1;
      for (let length = border[text.length - 1]; length > 0; length = border[length - 1]) palindrome[length] = 1;

      let node = 0;
      for (let depth = 0; ; depth++) {
        const rest = probe.length - depth;
        if (keyAt[node] >= 0 && palindrome[rest]) report(keyAt[node], index, rest);
        if (rest === 0) break;
        node = step(node, probe.charCodeAt(depth));
        if (node === 0) break;
      }
    });
  };

  const pairs: number[][] = [];
  // The left word is at least as long as the right one.
  match(reversed, words, reversed, (key, probe) => {
    if (key !== probe) pairs.push([probe, key]);
  });
  // The right word is strictly longer.
  match(words, reversed, words, (key, probe, rest) => {
    if (rest > 0) pairs.push([key, probe]);
  });
  return pairs;
}
