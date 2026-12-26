// Time: O(n)
// Space: O(n)
// Topic: Greedy, String
function strongPasswordChecker(password: string): number {
  const n = password.length;
  const missing = [/[a-z]/, /[A-Z]/, /[0-9]/].filter((kind) => !kind.test(password)).length;
  if (n < 6) return Math.max(missing, 6 - n);

  let replacements = 0;
  // Runs by length modulo 3: shortening one by residue + 1 characters saves one replacement.
  const byResidue = [0, 0, 0];
  for (const run of password.match(/(.)\1{2,}/g) ?? []) {
    replacements += Math.floor(run.length / 3);
    byResidue[run.length % 3]++;
  }
  if (n <= 20) return Math.max(missing, replacements);

  const deletions = n - 20;
  let budget = deletions;
  for (const residue of [0, 1]) {
    const runs = Math.min(byResidue[residue], Math.floor(budget / (residue + 1)));
    budget -= runs * (residue + 1);
    replacements -= runs;
  }
  // Afterwards every saved replacement costs three deletions.
  replacements = Math.max(0, replacements - Math.floor(budget / 3));
  return deletions + Math.max(missing, replacements);
}
