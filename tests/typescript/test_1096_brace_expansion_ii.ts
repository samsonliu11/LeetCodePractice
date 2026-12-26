import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { braceExpansionII } from "./solution.js";

// Rewrites one innermost brace pair at a time.
function rewrite(expression: string): string[] {
  const words = new Set<string>();
  const pending = [expression];
  for (let text = pending.pop(); text !== undefined; text = pending.pop()) {
    const match = /\{([^{}]*)\}/.exec(text);
    if (!match) words.add(text);
    else for (const option of match[1].split(",")) pending.push(text.replace(match[0], option));
  }
  return [...words].sort();
}

function expression(r: Random, depth: number): string {
  let text = "";
  for (let parts = r.int(1, 3); parts > 0; parts--) {
    if (depth === 0 || r.bool()) text += r.pick("abc");
    else text += `{${Array.from({ length: r.int(1, 3) }, () => expression(r, depth - 1)).join(",")}}`;
  }
  return text;
}

test("examples", () => {
  equal(braceExpansionII("{a,b}{c,{d,e}}"), ["ac", "ad", "ae", "bc", "bd", "be"]);
  equal(braceExpansionII("{{a,z},a{b,c},{ab,z}}"), ["a", "ab", "ac", "z"]);
});

test("random against rewriting", () => {
  const r = new Random();
  let checked = 0;
  while (checked < 1500) {
    const text = expression(r, 2);
    if (text.length > 26) continue;
    checked++;
    equal(braceExpansionII(text), rewrite(text), text);
  }
});

test("largest expansions", () => {
  equal(within(500, () => braceExpansionII("{a,b,c}".repeat(8))).length, 3 ** 8);
  equal(within(500, () => braceExpansionII("{a,b}".repeat(12))).length, 2 ** 12);
  equal(braceExpansionII("{".repeat(29) + "z" + "}".repeat(29)), ["z"]);
});
