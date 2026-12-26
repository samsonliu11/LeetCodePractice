// Time: O(p * 2^s) for p people and s skills
// Space: O(2^s)
// Topic: Dynamic Programming, Bitmask
function smallestSufficientTeam(req_skills: string[], people: string[][]): number[] {
  const bit = new Map(req_skills.map((skill, i) => [skill, 1 << i]));
  const skills = people.map((person) => person.reduce((mask, skill) => mask | (bit.get(skill) ?? 0), 0));
  const full = (1 << req_skills.length) - 1;
  // For every skill set: the smallest team size, its last member and the set before that member.
  const size = new Int32Array(full + 1).fill(people.length + 1);
  const member = new Int32Array(full + 1);
  const before = new Int32Array(full + 1);
  size[0] = 0;
  for (let mask = 0; mask < full; mask++) {
    skills.forEach((own, person) => {
      const after = mask | own;
      if (size[mask] + 1 < size[after]) {
        size[after] = size[mask] + 1;
        member[after] = person;
        before[after] = mask;
      }
    });
  }
  const team: number[] = [];
  for (let mask = full; mask > 0; mask = before[mask]) team.push(member[mask]);
  return team;
}
