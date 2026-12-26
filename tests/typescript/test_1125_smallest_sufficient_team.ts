import test from "node:test";

import { Random, equal, ok, range, sorted, within } from "./helpers.js";
import { smallestSufficientTeam } from "./solution.js";

test("examples", () => {
  equal(sorted(smallestSufficientTeam(["java", "nodejs", "reactjs"], [["java"], ["nodejs"], ["nodejs", "reactjs"]])), sorted([0, 2]));
  equal(sorted(smallestSufficientTeam(["algorithms", "math", "java", "reactjs", "csharp", "aws"], [["algorithms", "math", "java"], ["algorithms", "math", "reactjs"], ["java", "csharp", "aws"], ["reactjs", "csharp"], ["csharp", "math"], ["aws", "java"]])), sorted([1, 2]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 800; round++) {
    const skills = [..."abcdef"].slice(0, r.int(1, 6));
    const people = range(r.int(1, 8)).map(() => skills.filter(() => r.bool(0.35)));
    const covers = (team: number[]): boolean => skills.every((skill) => team.some((person) => people[person].includes(skill)));
    if (!covers(range(people.length))) continue;
    let best = Infinity;
    for (let mask = 1; mask < 1 << people.length; mask++) {
      const team = range(people.length).filter((i) => (mask >> i) & 1);
      if (covers(team)) best = Math.min(best, team.length);
    }
    const team = smallestSufficientTeam(skills, people);
    ok(covers(team) && team.length === best, [skills, people, team, best]);
  }
});

test("large", () => {
  const skills = [..."abcdefghijklmnop"];
  const people = range(60).map((i) => (i < 44 ? skills.filter((_, j) => j !== i % 16 && j < 15) : [skills[i - 44]]));
  equal(within(2000, () => smallestSufficientTeam(skills, people)).length, 2);
  equal(sorted(within(2000, () => smallestSufficientTeam(skills, skills.map((skill) => [skill])))), range(16));
});
