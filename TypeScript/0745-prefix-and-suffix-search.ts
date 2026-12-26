// Time: O(n * L^3) to build, O(L) per query
// Space: O(n * L^3)
// Topic: String, Hash Table, Design
class WordFilter {
  private readonly latest = new Map<string, number>();

  constructor(words: string[]) {
    words.forEach((word, index) => {
      for (let prefix = 1; prefix <= word.length; prefix++) {
        for (let start = 0; start < word.length; start++) {
          // Later words overwrite earlier ones, which keeps the largest index.
          this.latest.set(`${word.slice(0, prefix)}#${word.slice(start)}`, index);
        }
      }
    });
  }

  f(pref: string, suff: string): number {
    return this.latest.get(`${pref}#${suff}`) ?? -1;
  }
}
