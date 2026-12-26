import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { deleteDuplicateFolder } from "./solution.js";

function brute(paths: string[][]): string[][] {
  const names = paths.map((path) => `${path.join("/")}/`);
  const content = names.map((name) =>
    names.filter((other) => other !== name && other.startsWith(name)).map((other) => other.slice(name.length)).sort().join(" "),
  );
  const marked = names.filter((_, i) => content[i] !== "" && content.filter((c) => c === content[i]).length > 1);
  return paths.filter((_, i) => !marked.some((name) => names[i].startsWith(name)));
}

test("examples", () => {
  equal(sorted(deleteDuplicateFolder([["a"], ["c"], ["d"], ["a", "b"], ["c", "b"], ["d", "a"]])), sorted([["d"], ["d", "a"]]));
  equal(sorted(deleteDuplicateFolder([["a"], ["c"], ["a", "b"], ["c", "b"], ["a", "b", "x"], ["a", "b", "x", "y"], ["w"], ["w", "y"]])), sorted([["c"], ["c", "b"], ["a"], ["a", "b"]]));
  equal(sorted(deleteDuplicateFolder([["a", "b"], ["c", "d"], ["c"], ["a"]])), sorted([["c"], ["c", "d"], ["a"], ["a", "b"]]));
});

test("random against pairwise comparison", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const folders = new Map<string, string[]>();
    for (let i = r.int(1, 12); i > 0; i--) {
      const parent = r.pick([[], ...folders.values()]);
      const path = [...parent, r.pick(["a", "b", "c", "ab"])];
      folders.set(path.join("/"), path);
    }
    const paths = r.shuffle([...folders.values()]);
    equal(sorted(deleteDuplicateFolder(paths)), sorted(brute(paths)), paths);
  }
});

test("large", () => {
  const chain = range(500, 1).map((length) => Array<string>(length).fill("a"));
  equal(within(400, () => deleteDuplicateFolder(chain)).length, 500);
  const wide = range(20000).map((i) => [i.toString(26).replace(/./g, (c) => String.fromCharCode(97 + parseInt(c, 26)))]);
  equal(within(400, () => deleteDuplicateFolder(wide)).length, 20000);
  const twins = range(9999).flatMap((i) => [[wide[i][0]], [wide[i][0], "x"]]);
  equal(within(400, () => deleteDuplicateFolder(twins)), []);
});
