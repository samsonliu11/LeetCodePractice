// Time: O(n log n + V log log V) for values up to V
// Space: O(n + V)
// Topic: Union-Find, Number Theory, Sorting
function gcdSort(nums: number[]): boolean {
  const limit = nums.reduce((a, b) => Math.max(a, b));
  const present = new Uint8Array(limit + 1);
  for (const value of nums) present[value] = 1;
  const parent = Int32Array.from({ length: limit + 1 }, (_, i) => i);
  const find = (x: number): number => {
    while (parent[x] !== x) x = parent[x] = parent[parent[x]];
    return x;
  };
  // Join every present value with its prime factors.
  const composite = new Uint8Array(limit + 1);
  for (let prime = 2; prime <= limit; prime++) {
    if (composite[prime]) continue;
    for (let multiple = prime; multiple <= limit; multiple += prime) {
      composite[multiple] = 1;
      if (present[multiple]) parent[find(multiple)] = find(prime);
    }
  }
  // Within a component any arrangement is possible, so each value needs a place of its component.
  const target = Int32Array.from(nums).sort();
  return nums.every((value, i) => find(value) === find(target[i]));
}
